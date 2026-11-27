// ======================================================================
/*!
 * \file
 * \brief Regression tests for class NFmiMetTime
 */
// ======================================================================

#include "NFmiMetTime.h"
#include "NFmiStaticTime.h"
#include "NFmiString.h"
#include "NFmiTimePeriod.h"
#include <macgyver/DateTime.h>
#include <macgyver/LocalDateTime.h>
#include <regression/tframe.h>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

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
// D18: the local time zone conventions as they are now. These tests document the current
// behaviour for a decision, they do not claim it is correct:
//  - NFmiTime(Fmi::LocalDateTime) keeps the UTC clock time and stores the zone difference
//    as local - UTC (+3 for Helsinki in summer), while SetZoneDifferenceHour and
//    CalcZoneDifferenceHour use UTC - local (-3)
//  - GetLocalHour = hour - zone difference, so it is wrong for such times and can be negative
//  - CalcZoneDifferenceHour uses the DST state of the machine now, not of the time, and adds
//    the DST hour in the west where it should subtract it (New York in summer 6, not 4)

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
  }
  ~TZGuard()
  {
    if (hadTZ)
      setenv("TZ", oldTZ.c_str(), 1);
    else
      unsetenv("TZ");
    tzset();
  }
  TZGuard(const TZGuard &) = delete;
  TZGuard &operator=(const TZGuard &) = delete;

 private:
  bool hadTZ = false;
  std::string oldTZ;
};
}  // namespace

void zone_from_local_date_time()
{
  struct Case
  {
    const char *utc;
    const char *zone;
    int hour;       // the hour stored in NFmiTime
    int zonediff;   // GetZoneDifferenceHour
    int localhour;  // GetLocalHour (the true local hour in the comment)
  };
  const Case cases[] = {{"2026-07-01 12:00:00", "Europe/Helsinki", 12, 3, 9},     // true 15
                        {"2026-01-15 12:00:00", "Europe/Helsinki", 12, 2, 10},    // true 14
                        {"2026-07-01 01:00:00", "Europe/Helsinki", 1, 3, -2},     // true 4
                        {"2026-07-01 12:00:00", "America/New_York", 12, -4, 16},  // true 8
                        {"2026-01-15 12:00:00", "America/New_York", 12, -5, 17},  // true 7
                        {"2026-07-01 23:00:00", "America/New_York", 23, -4, 3}};  // true 19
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
    int helsinki;  // CalcZoneDifferenceHour(25)
    int newyork;   // CalcZoneDifferenceHour(-74)
  };
  // POSIX zones with daylight saving time in effect all year make the results independent of
  // the date the test is run
  const Case cases[] = {{"UTC0", -2, 5},
                        {"EET-2EEST,0/0,J365/25", -3, 6},  // true UTC - local: -3 and 4
                        {"EST5EDT,0/0,J365/25", -3, 6}};
  for (const auto &c : cases)
  {
    TZGuard guard(c.tz);
    ZoneTime t(2026, 1, 15, 12);  // a winter date: the date of the time is not used
    if (t.CalcZoneDifferenceHour(25) != c.helsinki || t.CalcZoneDifferenceHour(-74) != c.newyork)
      TEST_FAILED(std::string("TZ=") + c.tz + ": expected " + std::to_string(c.helsinki) + " and " +
                  std::to_string(c.newyork) + ", got " +
                  std::to_string(t.CalcZoneDifferenceHour(25)) + " and " +
                  std::to_string(t.CalcZoneDifferenceHour(-74)));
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
    TEST(zone_from_local_date_time);
    TEST(zone_difference_from_longitude);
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
