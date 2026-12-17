// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiMetTime
 */
// ======================================================================

#include "NFmiLocalZone.h"
#include "NFmiMetTime.h"
#include "NFmiStaticTime.h"
#include "NFmiString.h"
#include "NFmiTimePeriod.h"
#include <macgyver/DateTime.h>
#include <macgyver/LocalDateTime.h>
#include <regression/tframe.h>
#include <atomic>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <thread>

using namespace std;
using Fmi::date_time::time_from_string;

//! Protection against conflicts with global functions
namespace NFmiMetTimeTest
{
// ----------------------------------------------------------------------

void construct_from_ptime()
{
  using Fmi::DateTime;

  {
    Fmi::DateTime pt = time_from_string("2015-10-25 03:00:00");
    NFmiMetTime t(pt);
    std::string res = t.ToStr(kYYYYMMDDHHMMSS).CharPtr();
    if (res != "20151025030000")
      TEST_FAILED("Incorrect result " + res + ", expecting 20151025030000");
  }

  {
    Fmi::DateTime pt = time_from_string("2015-10-25 04:00:00");
    NFmiMetTime t(pt);
    std::string res = t.ToStr(kYYYYMMDDHHMMSS).CharPtr();
    if (res != "20151025040000")
      TEST_FAILED("Incorrect result " + res + ", expecting 20151025040000");
  }

  {
    Fmi::DateTime pt = time_from_string("2015-10-25 05:00:00");
    NFmiMetTime t(pt);
    std::string res = t.ToStr(kYYYYMMDDHHMMSS).CharPtr();
    if (res != "20151025050000")
      TEST_FAILED("Incorrect result " + res + ", expecting 20151025050000");
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void construct_from_local_date_time()
{
  using Fmi::LocalDateTime;
  using Fmi::TimeZonePtr;
  using Fmi::DateTime;

  {
    Fmi::DateTime pt = time_from_string("2015-10-25 03:00:00");
    Fmi::TimeZonePtr zone("Europe/Stockholm");
    Fmi::LocalDateTime ldt(pt, zone);

    NFmiMetTime t(ldt);
    std::string res = t.ToStr(kYYYYMMDDHHMMSS).CharPtr();
    if (res != "20151025030000")
      TEST_FAILED("Incorrect result " + res + ", expecting 20151025030000");
  }

  {
    Fmi::DateTime pt = time_from_string("2015-10-25 05:00:00");
    Fmi::TimeZonePtr zone("Europe/Helsinki");
    Fmi::LocalDateTime ldt(pt, zone);

    NFmiMetTime t(ldt);
    std::string res = t.ToStr(kYYYYMMDDHHMMSS).CharPtr();
    if (res != "20151025050000")
      TEST_FAILED("Incorrect result " + res + ", expecting 20151025050000");
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void posixtime()
{
  using Fmi::DateTime;

  NFmiMetTime t(2013, 10, 25, 1, 2, 3, 0);
  Fmi::DateTime res = t.PosixTime();
  if (res != time_from_string("2013-10-25 01:02:00"))
    TEST_FAILED("Incorrect result " + to_simple_string(res) + " for " +
                t.ToStr(kYYYYMMDDHHMMSS).CharPtr());

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void implicit_conversion()
{
  using Fmi::DateTime;

  NFmiMetTime t(2013, 10, 25, 1, 2, 3, 0);
  Fmi::DateTime res = t;
  if (res != time_from_string("2013-10-25 01:02:00"))
    TEST_FAILED("Incorrect result " + to_simple_string(res) + " for " +
                t.ToStr(kYYYYMMDDHHMMSS).CharPtr());

  TEST_PASSED();
}

// ----------------------------------------------------------------------

// Stepping back by months over the turn of the year gave a wrong month

void previousmettime_months()
{
  struct Case
  {
    short year, month;
    long months;
    short expectedYear, expectedMonth;
  };
  const Case cases[] = {{2020, 2, 3, 2019, 11},
                        {2020, 1, 2, 2019, 11},
                        {2020, 3, 5, 2019, 10},
                        {2020, 1, 1, 2019, 12},
                        {2020, 12, 12, 2019, 12},
                        {2020, 6, 3, 2020, 3}};

  for (const auto& c : cases)
  {
    NFmiMetTime t(c.year, c.month, 15, 12, 0, 0, 60);
    t.PreviousMetTime(NFmiTimePerioid(0, c.months, 0, 0, 0, 0));
    if (t.GetYear() != c.expectedYear || t.GetMonth() != c.expectedMonth)
      TEST_FAILED(std::to_string(c.year) + "-" + std::to_string(c.month) + " minus " +
                  std::to_string(c.months) + " months should be " +
                  std::to_string(c.expectedYear) + "-" + std::to_string(c.expectedMonth) +
                  ", not " + std::to_string(t.GetYear()) + "-" + std::to_string(t.GetMonth()));

    // and forwards back to the start
    t.NextMetTime(NFmiTimePerioid(0, c.months, 0, 0, 0, 0));
    if (t.GetYear() != c.year || t.GetMonth() != c.month)
      TEST_FAILED(std::to_string(c.expectedYear) + "-" + std::to_string(c.expectedMonth) +
                  " plus " + std::to_string(c.months) + " months should be " +
                  std::to_string(c.year) + "-" + std::to_string(c.month) + ", not " +
                  std::to_string(t.GetYear()) + "-" + std::to_string(t.GetMonth()));
  }
  TEST_PASSED();
}

// ----------------------------------------------------------------------

void now()
{
  // The same steps with a fixed time: constructing from 12:45:10 must not move the hour
  // when the time step is one minute (the default 60 minute step rounds to 13:00)
  NFmiTime fixed(2024, 1, 1, 12, 45, 10);
  NFmiMetTime rounded(fixed, 1);
  if (rounded.GetHour() != 12 || rounded.GetMin() != 45)
    TEST_FAILED("A one minute time step must not change 12:45");

  // The wall clock: was one hour ahead when the minute is 30...59
  std::time_t before = std::time(nullptr);
  NFmiMetTime t = NFmiMetTime::now();
  std::time_t after = std::time(nullptr);
  std::time_t epoch = t.EpochTime();
  if (epoch < before - 1 || epoch > after + 1)
    TEST_FAILED("now() is " + std::string(t.ToStr(kYYYYMMDDHHMMSS).CharPtr()) + " UTC, which is " +
                std::to_string(epoch - before) + " seconds from the system clock");
  if (t.GetTimeStep() != 60)
    TEST_FAILED("now() must keep the default time step of 60 minutes");

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * The actual test suite
 */
// ----------------------------------------------------------------------

// ----------------------------------------------------------------------
// D18: the local time zone conventions. The zone difference is UTC - local everywhere
// (Helsinki -3 in summer): NFmiTime(Fmi::LocalDateTime) keeps the UTC clock time and stores
// UTC - local, GetLocalHour gives the local hour 0-23, and CalcZoneDifferenceHour takes the
// daylight saving time state from the date of the time, subtracting it on both sides of Greenwich

namespace
{
struct ZoneTime : public NFmiTime
{
  using NFmiTime::NFmiTime;
  using NFmiTime::CalcZoneDifferenceHour;
};

NFmiMetTime FromLocal(const char *theUtc, const char *theZone)
{
  return NFmiMetTime(
      Fmi::LocalDateTime(Fmi::DateTime::from_string(theUtc), Fmi::TimeZonePtr(theZone)));
}

// Restores the TZ environment variable at the end of a test
class TZGuard
{
 public:
  explicit TZGuard(const char *theTZ)
  {
    const char *old = getenv("TZ");
    hadTZ = (old != nullptr);
    if (hadTZ)
      oldTZ = old;
    setenv("TZ", theTZ, 1);
    tzset();
    NFmiTime::ResetLocalZone();
  }
  ~TZGuard()
  {
    if (hadTZ)
      setenv("TZ", oldTZ.c_str(), 1);
    else
      unsetenv("TZ");
    tzset();
    NFmiTime::ResetLocalZone();
  }
  TZGuard(const TZGuard &) = delete;
  TZGuard &operator=(const TZGuard &) = delete;

 private:
  bool hadTZ = false;
  std::string oldTZ;
};
}  // namespace

void local_zone_regressions()
{
  struct Case
  {
    const char* tz;
    long standard;
    long winterOffset;
    bool winterDst;
    long summerOffset;
    bool summerDst;
  };
  const Case cases[] = {
      {"/usr/share/zoneinfo/Europe/Helsinki", 7200, 7200, false, 10800, true},
      {"/usr/share/zoneinfo/Australia/Lord_Howe", 37800, 39600, true, 37800, false},
      {"AAA0BBB0,M3.2.0,M11.1.0", 0, 0, false, 0, true},
      {"AAA0BBB0:00:30,M3.2.0,M11.1.0", 0, 0, false, -30, true},
      {"AAA0BBB-0:01,0/0,J365/24:01", 0, 60, true, 60, true},
      {"AAA0BBB-0:00:30,0/0,J365/24:00:30", 0, 30, true, 30, true},
      {"AAA0BBB-2,0/0,J365/26", 0, 7200, true, 7200, true}};
  const std::time_t winter = 1768478400;  // 2026-01-15 12:00 UTC
  const std::time_t summer = 1782907200;  // 2026-07-01 12:00 UTC
  for (const auto& c : cases)
  {
    TZGuard guard(c.tz);
    if (NFmiLocalZone::StandardOffset() != c.standard)
      TEST_FAILED(std::string(c.tz) + ": incorrect standard offset");
    const auto january = NFmiLocalZone::InfoAt(winter);
    const auto july = NFmiLocalZone::InfoAt(summer);
    if (january.offset != c.winterOffset || january.isdst != c.winterDst ||
        july.offset != c.summerOffset || july.isdst != c.summerDst ||
        (NFmiLocalZone::LocalTime(summer).tm_isdst > 0) != c.summerDst)
      TEST_FAILED(std::string(c.tz) + ": incorrect local timezone information");
  }
  {
    TZGuard guard("/usr/share/zoneinfo/Europe/Helsinki");
    std::atomic<bool> running{true};
    std::thread other([&running]
                      {
                        const std::time_t now = std::time(nullptr);
                        struct tm parts{};
                        while (running.load())
                          ::localtime_r(&now, &parts);
                      });
    bool correct = true;
    for (int i = 0; i < 1000; ++i)
    {
      NFmiLocalZone::Reset();
      if (NFmiLocalZone::StandardOffset() != 7200)
        correct = false;
    }
    running.store(false);
    other.join();
    if (!correct)
      TEST_FAILED("Concurrent libc conversions produced an incorrect standard offset");
  }
  TEST_PASSED();
}

void zone_from_local_date_time()
{
  struct Case
  {
    const char *utc;
    const char *zone;
    int hour;       // the hour stored in NFmiTime
    int zonediff;   // GetZoneDifferenceHour
    int localhour;  // GetLocalHour
  };
  const Case cases[] = {{"2026-07-01 12:00:00", "Europe/Helsinki", 12, -3, 15},
                        {"2026-01-15 12:00:00", "Europe/Helsinki", 12, -2, 14},
                        {"2026-07-01 01:00:00", "Europe/Helsinki", 1, -3, 4},
                        {"2026-07-01 22:00:00", "Europe/Helsinki", 22, -3, 1},
                        {"2026-07-01 12:00:00", "America/New_York", 12, 4, 8},
                        {"2026-01-15 12:00:00", "America/New_York", 12, 5, 7},
                        {"2026-07-01 23:00:00", "America/New_York", 23, 4, 19},
                        {"2026-07-01 01:00:00", "America/New_York", 1, 4, 21}};
  for (const auto &c : cases)
  {
    NFmiMetTime t = FromLocal(c.utc, c.zone);
    std::string name = std::string(c.zone) + " " + c.utc;
    if (t.GetHour() != c.hour || t.GetZoneDifferenceHour() != c.zonediff ||
        t.GetLocalHour() != c.localhour)
      TEST_FAILED(name + ": expected hour " + std::to_string(c.hour) + " zone difference " +
                  std::to_string(c.zonediff) + " local hour " + std::to_string(c.localhour) +
                  ", got " + std::to_string(t.GetHour()) + " " +
                  std::to_string(t.GetZoneDifferenceHour()) + " " +
                  std::to_string(t.GetLocalHour()));
  }
  TEST_PASSED();
}

void zone_difference_from_longitude()
{
  struct Case
  {
    const char *tz;
    int month;     // of the time: January or July 2026
    int helsinki;  // CalcZoneDifferenceHour(25)
    int newyork;   // CalcZoneDifferenceHour(-74)
  };
  // The machine time zone only gives the daylight saving time rules, the date is that of the
  // time. The last zone has daylight saving time all year.
  const Case cases[] = {{"UTC0", 1, -2, 5},
                        {"UTC0", 7, -2, 5},
                        {"EET-2EEST,M3.5.0/3,M10.5.0/4", 1, -2, 5},
                        {"EET-2EEST,M3.5.0/3,M10.5.0/4", 7, -3, 4},
                        {"EST5EDT,M3.2.0,M11.1.0", 1, -2, 5},
                        {"EST5EDT,M3.2.0,M11.1.0", 7, -3, 4},
                        {"EET-2EEST,0/0,J365/25", 1, -3, 4}};
  for (const auto &c : cases)
  {
    TZGuard guard(c.tz);
    ZoneTime t(2026, c.month, 15, 12);
    if (t.CalcZoneDifferenceHour(25) != c.helsinki || t.CalcZoneDifferenceHour(-74) != c.newyork)
      TEST_FAILED(std::string("TZ=") + c.tz + " month " + std::to_string(c.month) +
                  ": expected " + std::to_string(c.helsinki) + " and " +
                  std::to_string(c.newyork) + ", got " +
                  std::to_string(t.CalcZoneDifferenceHour(25)) + " and " +
                  std::to_string(t.CalcZoneDifferenceHour(-74)));
  }
  TEST_PASSED();
}

void zone_difference_from_machine()
{
  TZGuard guard("EET-2EEST,M3.5.0/3,M10.5.0/4");
  NFmiTime winter(2026, 1, 15, 12);
  NFmiTime summer(2026, 7, 15, 12);
  if (winter.GetZoneDifferenceHour() != -2 || summer.GetZoneDifferenceHour() != -3)
    TEST_FAILED("expected -2 in January and -3 in July, got " +
                std::to_string(winter.GetZoneDifferenceHour()) + " and " +
                std::to_string(summer.GetZoneDifferenceHour()));
  // The time is local wall clock time: 02:30 is still summer time on the night DST ends (04:00)
  NFmiTime lastsummer(2026, 10, 25, 2, 30);
  if (lastsummer.GetZoneDifferenceHour() != -3)
    TEST_FAILED("expected -3 at 2026-10-25 02:30 local time, got " +
                std::to_string(lastsummer.GetZoneDifferenceHour()));
  TEST_PASSED();
}

// SetZoneDifferenceHour reads the fields as local time like mktime(tm_isdst=-1) does, without
// calling it (glibc mktime stats the zone file per call when TZ is unset). Inside a clock change
// hour the zone after the change is used: a skipped time (spring) is summer time, a repeated
// time (autumn) is standard time.
void zone_difference_like_mktime()
{
  struct Clock
  {
    int month, day, hour, minute;
    int zonediff;
  };
  struct Zone
  {
    const char* tz;
    Clock skipped;   // a time in the hour skipped in spring 2026
    Clock repeated;  // a time in the hour repeated in autumn 2026
  };
  const Zone zones[] = {{"Europe/Helsinki", {3, 29, 3, 30, -3}, {10, 25, 3, 30, -2}},
                        {"America/New_York", {3, 8, 2, 30, 4}, {11, 1, 1, 30, 5}},
                        {"Australia/Sydney", {10, 4, 2, 30, -11}, {4, 5, 2, 30, -10}},
                        {"EET-2EEST,M3.5.0/3,M10.5.0/4", {3, 29, 3, 30, -3}, {10, 25, 3, 30, -2}}};

  for (const auto& z : zones)
  {
    TZGuard guard(z.tz);
    for (const auto& c : {z.skipped, z.repeated})
    {
      NFmiTime t(2026, c.month, c.day, c.hour, c.minute);
      if (t.GetZoneDifferenceHour() != c.zonediff)
        TEST_FAILED(std::string("TZ=") + z.tz + " " + t.ToStr(kYYYYMMDDHHMM).CharPtr() +
                    ": expected " + std::to_string(c.zonediff) + ", got " +
                    std::to_string(t.GetZoneDifferenceHour()));
    }

    // Daylight saving time before 1970 in July: Finland in 1942 only, the USA in both years,
    // and never in Sydney where it is winter
    if (z.tz == std::string("Europe/Helsinki") || z.tz == std::string("America/New_York") ||
        z.tz == std::string("Australia/Sydney"))
    {
      const bool helsinki = (z.tz == std::string("Europe/Helsinki"));
      const bool newyork = (z.tz == std::string("America/New_York"));
      const int expected1942 = (helsinki ? -3 : newyork ? 4 : -10);
      const int expected1960 = (helsinki ? -2 : newyork ? 4 : -10);
      NFmiTime t1942(1942, 7, 1, 12, 0);
      NFmiTime t1960(1960, 7, 1, 12, 0);
      if (t1942.GetZoneDifferenceHour() != expected1942)
        TEST_FAILED(std::string("TZ=") + z.tz + " 1942-07-01: expected " +
                    std::to_string(expected1942) + ", got " +
                    std::to_string(t1942.GetZoneDifferenceHour()));
      if (t1960.GetZoneDifferenceHour() != expected1960)
        TEST_FAILED(std::string("TZ=") + z.tz + " 1960-07-01: expected " +
                    std::to_string(expected1960) + ", got " +
                    std::to_string(t1960.GetZoneDifferenceHour()));
    }

    // Every quarter hour of two years against mktime
    for (int year = 2025; year <= 2026; year++)
      for (int month = 1; month <= 12; month++)
        for (int day = 1; day <= NFmiTime::DaysInMonth(month, year); day++)
          for (int minute = 0; minute < 24 * 60; minute += 15)
          {
            // mktime with the given DST state, true if the time exists in that state
            auto local = [&](int isdst, struct tm& parts)
            {
              parts = tm{};
              parts.tm_year = year - 1900;
              parts.tm_mon = month - 1;
              parts.tm_mday = day;
              parts.tm_hour = minute / 60;
              parts.tm_min = minute % 60;
              parts.tm_isdst = isdst;
              (void)::mktime(&parts);
              return (parts.tm_isdst == isdst && parts.tm_hour == minute / 60 &&
                      parts.tm_min == minute % 60);
            };
            // In the repeated hour mktime(tm_isdst=-1) depends on the previous call, the
            // standard time is used there
            struct tm parts{};
            struct tm summer{};
            if (!(local(0, parts) && local(1, summer)))
              (void)local(-1, parts);
            const int expected = static_cast<int>(timezone / 3600 - (parts.tm_isdst > 0 ? 1 : 0));

            NFmiTime t(year, month, day, minute / 60, minute % 60);
            if (t.GetZoneDifferenceHour() != expected)
              TEST_FAILED(std::string("TZ=") + z.tz + " " + t.ToStr(kYYYYMMDDHHMM).CharPtr() +
                          ": mktime gives " + std::to_string(expected) + ", got " +
                          std::to_string(t.GetZoneDifferenceHour()));
          }
  }
  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  virtual const char* error_message_prefix() const { return "\n\t"; }
  void test(void)
  {
    TEST(posixtime);
    TEST(implicit_conversion);
    TEST(construct_from_ptime);
    TEST(construct_from_local_date_time);
    TEST(previousmettime_months);
    TEST(now);
    TEST(local_zone_regressions);
    TEST(zone_from_local_date_time);
    TEST(zone_difference_from_longitude);
    TEST(zone_difference_from_machine);
    TEST(zone_difference_like_mktime);
  }
};

}  // namespace NFmiMetTimeTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiMetTime tester" << endl << "================" << endl;
  NFmiMetTimeTest::tests t;
  return t.run();
}

// ======================================================================
