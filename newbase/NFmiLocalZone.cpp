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
 * The date library needs no lock, and it also tells the time range for
 * which a UTC offset is valid. Each thread caches the latest range, hence
 * most lookups are two comparisons.
 *
 * The time zone is resolved only once per thread: TZ is assumed not to
 * change during program execution. A program which does change it must
 * call NFmiLocalZone::Reset (or NFmiTime::ResetLocalZone).
 *
 * libc is used whenever the date library cannot be trusted to agree with
 * it: when TZ is not a zone name known to the date library (a POSIX rule
 * string such as "EET-2EEST", or a path), and for times outside the
 * transitions listed in the zone file, where libc follows the POSIX rule
 * in the footer of the file.
 */
// ======================================================================

#include "NFmiLocalZone.h"
#include <macgyver/DateTime.h>
#include <macgyver/Exception.h>
#include <chrono>

#ifndef _MSC_VER
#include <atomic>
#include <cstdlib>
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

// The limits of the times for which the date library is used
const std::time_t first_trusted_time = -5364662400;  // 1800-01-01
const std::time_t last_trusted_time = 32503680000;   // 3000-01-01

NFmiLocalZone::Info libc_zone_info(std::time_t t)
{
  struct tm parts{};
  ::localtime_r(&t, &parts);
  NFmiLocalZone::Info info;
  info.offset = parts.tm_gmtoff;
  info.isdst = (parts.tm_isdst > 0);
  return info;
}

class LocalZone
{
 public:
  long StandardOffset() const { return itsStandardOffset; }

  NFmiLocalZone::Info Info(std::time_t t)
  {
    if (t >= itsBegin && t < itsEnd)
      return itsCache;

    if (itsZone == nullptr)
      return libc_zone_info(t);

    try
    {
      const auto info = itsZone->get_info(date::sys_seconds(std::chrono::seconds(t)));
      const auto begin = static_cast<std::time_t>(info.begin.time_since_epoch().count());
      const auto end = static_cast<std::time_t>(info.end.time_since_epoch().count());

      // The first and the last range of the zone file are open ended
      if (begin < first_trusted_time || end > last_trusted_time)
        return libc_zone_info(t);

      itsBegin = begin;
      itsEnd = end;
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
  void Resolve(unsigned int theGeneration)
  {
    ::tzset();  // sets timezone
    itsStandardOffset = -timezone;
    itsBegin = 0;
    itsEnd = 0;
    itsGeneration = theGeneration;
    try
    {
      // The zone libc uses
      const char* tz = getenv("TZ");
      if (tz == nullptr)
        itsZone = date::current_zone();  // libc uses /etc/localtime too
      else
      {
        if (*tz == ':')
          ++tz;
        itsZone = date::locate_zone(*tz == '\0' ? "UTC" : tz);
      }
    }
    catch (...)
    {
      itsZone = nullptr;
    }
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
