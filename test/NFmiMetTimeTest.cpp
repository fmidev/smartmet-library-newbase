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
