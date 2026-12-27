// ======================================================================
/*!
 * \file NFmiLocalZone.cpp
 * \brief Local time zone conversions without the global lock of libc
 */
// ======================================================================
/*!
 * \namespace NFmiLocalZone
 *
 * glibc localtime_r and gmtime_r take a process wide lock on every call,
 * which makes time conversions a bottleneck in multithreaded programs.
 * The date library in macgyver needs no lock, and it also tells the time
 * range for which a UTC offset is valid. Each thread caches the latest
 * range, hence most lookups are two comparisons.
 *
 * The time zone is resolved only once per thread: TZ is assumed not to
 * change during program execution. A program which does change it must
 * call NFmiLocalZone::Reset (or NFmiTime::ResetLocalZone).
 *
 * The zone is chosen as glibc chooses it: TZ if it is set, otherwise
 * /etc/localtime, and UTC if that is missing. A zone name is looked up in
 * the time zone database, and a POSIX rule string such as
 * "EET-2EEST,M3.5.0/3,M10.5.0/4" becomes a zone of the date library with
 * date::time_zone::locate_posix_zone of macgyver. The rule in the footer
 * of a zone file, which covers the times after the last transition listed
 * in the file, is handled by macgyver too.
 *
 * libc is used only when the zone cannot be resolved otherwise, for
 * example when TZ is a path to a zone file. Then tzset is called once for
 * the whole process, never once per thread: with TZ unset glibc frees and
 * duplicates its copy of TZ on every tzset call.
 */
// ======================================================================

#include "NFmiLocalZone.h"
#include <macgyver/DateTime.h>
#include <macgyver/Exception.h>
#include <chrono>

#ifndef _MSC_VER
// ptz.h has to use the types of the date library, as in tz.cpp of macgyver
#undef HAS_CHRONO_20
#define HAS_CHRONO_20 0
#include <macgyver/date_time/date/ptz.h>
#include <atomic>
#include <cstdlib>
#include <mutex>
#include <optional>
#include <string>
#include <unistd.h>
#endif

namespace
{
// Break a time with the given UTC offset into fields without libc

struct tm make_tm(std::time_t theTime, long theOffset, int theDst)
{
  const long seconds_in_day = 24 * 3600;

  const long local = static_cast<long>(theTime) + theOffset;
  long days = local / seconds_in_day;
  long secs = local % seconds_in_day;
  if (secs < 0)
  {
    secs += seconds_in_day;
    --days;
  }

  const date::sys_days day{date::days(days)};
  const date::year_month_day ymd{day};
  const date::sys_days newyear = ymd.year() / date::January / 1;

  struct tm ret{};
  ret.tm_sec = static_cast<int>(secs % 60);
  ret.tm_min = static_cast<int>(secs / 60 % 60);
  ret.tm_hour = static_cast<int>(secs / 3600);
  ret.tm_mday = static_cast<int>(static_cast<unsigned int>(ymd.day()));
  ret.tm_mon = static_cast<int>(static_cast<unsigned int>(ymd.month())) - 1;
  ret.tm_year = static_cast<int>(ymd.year()) - 1900;
  ret.tm_wday = static_cast<int>(date::weekday(day).c_encoding());
  ret.tm_yday = static_cast<int>((day - newyear).count());
  ret.tm_isdst = theDst;
#ifndef _MSC_VER
  ret.tm_gmtoff = theOffset;
#endif
  return ret;
}

#ifndef _MSC_VER

std::atomic<unsigned int> local_zone_generation{1};

// ----------------------------------------------------------------------
// libc fallback

std::mutex tzset_mutex;
unsigned int tzset_generation = 0;  // guarded by tzset_mutex
long tzset_standard_offset = 0;     // guarded by tzset_mutex

long libc_standard_offset(unsigned int theGeneration)
{
  std::lock_guard<std::mutex> lock(tzset_mutex);
  if (tzset_generation != theGeneration)
  {
    ::tzset();
    const std::time_t now = std::time(nullptr);
    struct tm parts{};
    ::localtime_r(&now, &parts);
    // Interpret the same local clock reading as both standard time and UTC.
    parts.tm_hour = 12;
    parts.tm_min = 0;
    parts.tm_sec = 0;
    parts.tm_isdst = 0;
    struct tm utc_parts = parts;
    const std::time_t local = ::mktime(&parts);
    const std::time_t utc = ::timegm(&utc_parts);
    tzset_standard_offset = static_cast<long>(std::difftime(utc, local));
    tzset_generation = theGeneration;
  }
  return tzset_standard_offset;
}

NFmiLocalZone::Info libc_zone_info(std::time_t t)
{
  struct tm parts{};
  ::localtime_r(&t, &parts);
  NFmiLocalZone::Info info;
  info.offset = parts.tm_gmtoff;
  info.isdst = (parts.tm_isdst > 0);
  return info;
}

std::time_t to_time_t(date::sys_seconds t)
{
  return static_cast<std::time_t>(t.time_since_epoch().count());
}

// ----------------------------------------------------------------------

class LocalZone
{
 public:
  long StandardOffset() const { return itsStandardOffset; }

  NFmiLocalZone::Info Info(std::time_t t)
  {
    if (t >= itsBegin && t < itsEnd)
      return itsCache;

    if (UsesLibc())
      return libc_zone_info(t);

    try
    {
      const auto info = ZoneInfo(t);
      itsBegin = to_time_t(info.begin);
      itsEnd = to_time_t(info.end);
      itsCache.offset = static_cast<long>(info.offset.count());
      itsCache.isdst = (info.save != std::chrono::minutes(0));
      return itsCache;
    }
    catch (...)
    {
      return libc_zone_info(t);
    }
  }

  // The zone of the calling thread, resolved again if the zone has been reset
  static LocalZone& Instance()
  {
    thread_local LocalZone zone;
    const unsigned int generation = local_zone_generation.load(std::memory_order_acquire);
    if (zone.itsGeneration != generation)
      zone.Resolve(generation);
    return zone;
  }

 private:
  bool UsesLibc() const { return itsZone == nullptr; }

  date::sys_info ZoneInfo(std::time_t t) const
  {
    return itsZone->get_info(date::sys_seconds{std::chrono::seconds(t)});
  }

  void Resolve(unsigned int theGeneration)
  {
    itsGeneration = theGeneration;
    itsBegin = 0;
    itsEnd = 0;
    itsZone = nullptr;

    try
    {
      const auto posix_standard_offset = ResolveZone();
      if (itsZone != nullptr)
      {
        itsStandardOffset = (posix_standard_offset ? *posix_standard_offset : ZoneStandardOffset());
        return;
      }
    }
    catch (...)
    {
      itsZone = nullptr;
    }
    itsStandardOffset = libc_standard_offset(theGeneration);
  }

  // Choose the zone as glibc does. The zone stays unset if libc must be used. Returns the
  // standard offset of a POSIX rule string.
  std::optional<long> ResolveZone()
  {
    const char* tz = getenv("TZ");
    if (tz == nullptr)
    {
      try
      {
        itsZone = date::current_zone();  // from /etc/localtime
      }
      catch (...)
      {
        // glibc uses UTC if there is no /etc/localtime, libc if it cannot be identified
        if (::access("/etc/localtime", F_OK) != 0)
          itsZone = date::locate_zone("UTC");
      }
      return {};
    }

    if (*tz == ':')
      ++tz;
    if (*tz == '\0')
    {
      itsZone = date::locate_zone("UTC");
      return {};
    }
    if (*tz == '/')
      return {};  // a path to a zone file is left to libc

    try
    {
      itsZone = date::locate_zone(tz);
      return {};
    }
    catch (...)
    {
    }

    // A POSIX rule string, nullptr if it is not one
    const auto* zone = date::time_zone::locate_posix_zone(tz);
    if (zone == nullptr)
      return {};

    // The standard offset as glibc sets timezone, from the canonical form of the rule. It
    // cannot be deduced from the sys_info of the zone in general: a save of less than a minute
    // is rounded up to a minute, and with daylight saving time all year a save of exactly one
    // minute would be taken for the flag of a zone file.
    const std::string rule = zone->name();
    std::string name;
    auto pos = Posix::detail::read_name(rule, 0, name);
    std::chrono::seconds standard;
    pos = Posix::detail::read_signed_time(rule, pos, standard);
    if (pos < rule.size())
    {
      name.clear();
      pos = Posix::detail::read_name(rule, pos, name);
      if (!name.empty() && pos < rule.size() && rule[pos] != ',')
      {
        std::chrono::seconds daylight;
        Posix::detail::read_signed_time(rule, pos, daylight);
        // sys_info.save rounds up to minutes and cannot represent these DST states: left to libc
        if (daylight >= standard && daylight - standard < std::chrono::minutes(1))
          return {};
      }
    }
    itsZone = zone;
    return -static_cast<long>(standard.count());
  }

  // The UTC offset of the current or latest range without daylight saving time in a zone from
  // the database. glibc sets timezone from the current rule of the zone too.
  long ZoneStandardOffset() const
  {
    auto info = ZoneInfo(std::time(nullptr));
    for (int i = 0; i < 4 && info.save != std::chrono::minutes(0); i++)
      info = ZoneInfo(to_time_t(info.begin) - 1);

    const auto offset = static_cast<long>(info.offset.count());
    if (info.save == std::chrono::minutes(0))
      return offset;

    // Daylight saving time all year, as in a zone file footer rule such as
    // "EST5EDT4,0/0,J365/25" or "XXX3EDT4,0/0,J365/23" (negative). The save of the footer rule
    // is the actual amount, but for transitions listed in a zone file it is always one minute,
    // which only tells that daylight saving time is in effect.
    if (info.save != std::chrono::minutes(1))
      return offset - static_cast<long>(std::chrono::seconds(info.save).count());
    return offset - 3600;
  }

  unsigned int itsGeneration = 0;
  const date::time_zone* itsZone = nullptr;  // nullptr = use libc
  long itsStandardOffset = 0;
  std::time_t itsBegin = 0;  // itsCache is valid for itsBegin <= t < itsEnd
  std::time_t itsEnd = 0;
  NFmiLocalZone::Info itsCache;
};

#endif

}  // namespace

namespace NFmiLocalZone
{
// ----------------------------------------------------------------------
/*!
 * \brief Local standard time - UTC in seconds
 */
// ----------------------------------------------------------------------

long StandardOffset()
{
  try
  {
#ifdef _MSC_VER
    return -_timezone;
#else
    return LocalZone::Instance().StandardOffset();
#endif
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief The UTC offset and the daylight saving time state at the given instant
 */
// ----------------------------------------------------------------------

Info InfoAt(std::time_t theTime)
{
  try
  {
#ifdef _MSC_VER
    // No tm_gmtoff: daylight saving time is assumed to be one hour
    struct tm parts{};
    ::localtime_s(&parts, &theTime);
    Info info;
    info.isdst = (parts.tm_isdst > 0);
    info.offset = -_timezone + (info.isdst ? 3600 : 0);
    return info;
#else
    return LocalZone::Instance().Info(theTime);
#endif
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief The given instant as local time
 */
// ----------------------------------------------------------------------

struct tm LocalTime(std::time_t theTime)
{
  try
  {
#ifdef _MSC_VER
    struct tm ret{};
    ::localtime_s(&ret, &theTime);
    return ret;
#else
    const Info info = LocalZone::Instance().Info(theTime);
    return make_tm(theTime, info.offset, info.isdst ? 1 : 0);
#endif
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief The given instant as UTC time
 */
// ----------------------------------------------------------------------

struct tm UtcTime(std::time_t theTime)
{
  try
  {
    return make_tm(theTime, 0, 0);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Resolve the local time zone again
 */
// ----------------------------------------------------------------------

void Reset()
{
#ifndef _MSC_VER
  ++local_zone_generation;
#endif
}

}  // namespace NFmiLocalZone

// ======================================================================
