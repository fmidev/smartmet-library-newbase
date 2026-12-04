// ======================================================================
/*!
 * \file
 * \brief Regression tests for namespace NFmiTime
 */
// ======================================================================

#include "NFmiStringTools.h"
#include "NFmiTime.h"
#include <regression/tframe.h>
#include <ctime>
#include <iostream>
#include <string>

using namespace std;

//! Protection against conflicts with global functions
namespace NFmiTimeTest
{
class MyTime : public NFmiTime
{
 public:
  MyTime() : NFmiTime() {}
  MyTime(short year, short month, short day, short hour = 0, short min = 0)
      : NFmiTime(year, month, day, hour, min)
  {
  }

  long MyGetCompareValue() const { return GetCompareValue(); }
  void MyDecodeCompareValue(long value) { DecodeCompareValue(value); }
};

// ----------------------------------------------------------------------
/*!
 * \brief Test DaysInYear
 */
// ----------------------------------------------------------------------

void daysinyear()
{
  using NFmiStringTools::Convert;

  NFmiTime t;

  if (t.DaysInYear(2005) != 365)
    TEST_FAILED("There are 365 days in year 2005");
  if (t.DaysInYear(2004) != 366)
    TEST_FAILED("There are 366 days in year 2004");
  if (t.DaysInYear(2003) != 365)
    TEST_FAILED("There are 365 days in year 2003");
  if (t.DaysInYear(2002) != 365)
    TEST_FAILED("There are 365 days in year 2002");
  if (t.DaysInYear(2001) != 365)
    TEST_FAILED("There are 365 days in year 2001");
  if (t.DaysInYear(2000) != 366)
    TEST_FAILED("There are 366 days in year 2000");
  if (t.DaysInYear(1999) != 365)
    TEST_FAILED("There are 365 days in year 1999");

  if (t.DaysInYear(1900) != 365)
    TEST_FAILED("There are 365 days in year 1900");
  if (t.DaysInYear(2100) != 365)
    TEST_FAILED("There are 365 days in year 2100");
  if (t.DaysInYear(2200) != 365)
    TEST_FAILED("There are 365 days in year 2200");
  if (t.DaysInYear(2400) != 366)
    TEST_FAILED("There are 366 days in year 2400");

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Test GetCompareValue
 */
// ----------------------------------------------------------------------

void getcomparevalue()
{
  using NFmiStringTools::Convert;

  long value;

  {
    MyTime t(2002, 1, 1);
    if ((value = t.MyGetCompareValue()) != 0)
      TEST_FAILED("Value for 1.1.2002 00:00 should be 0, not " + Convert(value));
  }

  {
    MyTime t(2002, 1, 1, 1, 0);
    if ((value = t.MyGetCompareValue()) != 60)
      TEST_FAILED("Value for 1.1.2002 01:00 should be 60, not " + Convert(value));
  }

  {
    MyTime t(2002, 1, 1, 2, 15);
    if ((value = t.MyGetCompareValue()) != 135)
      TEST_FAILED("Value for 1.1.2002 02:15 should be 135, not " + Convert(value));
  }

  {
    MyTime t(2002, 1, 2, 0, 0);
    if ((value = t.MyGetCompareValue()) != 1440)
      TEST_FAILED("Value for 2.1.2002 00:00 should be 1440, not " + Convert(value));
  }

  {
    MyTime t(2002, 2, 1, 0, 0);
    if ((value = t.MyGetCompareValue()) != 44640)
      TEST_FAILED("Value for 1.2.2002 00:00 should be 44640, not " + Convert(value));
  }

  {
    MyTime t(2001, 12, 31, 23, 0);
    if ((value = t.MyGetCompareValue()) != -60)
      TEST_FAILED("Value for 31.12.2001 23:00 should be -60, not " + Convert(value));
  }

  {
    MyTime t(2001, 3, 1, 0, 0);
    if ((value = t.MyGetCompareValue()) != -440640)
      TEST_FAILED("Value for 3.1.2001 00:00 should be -440640, not " + Convert(value));
  }

  {
    MyTime t(2001, 2, 28, 0, 0);
    if ((value = t.MyGetCompareValue()) != -442080)
      TEST_FAILED("Value for 28.2.2001 00:00 should be -442080, not " + Convert(value));
  }

  {
    MyTime t(2000, 3, 1, 0, 0);
    if ((value = t.MyGetCompareValue()) != -966240)
      TEST_FAILED("Value for 1.3.2000 00:00 should be -966240, not " + Convert(value));
  }

  {
    MyTime t(2000, 2, 29, 0, 0);
    if ((value = t.MyGetCompareValue()) != -967680)
      TEST_FAILED("Value for 29.2.2000 00:00 should be -967680, not " + Convert(value));
  }

  {
    MyTime t(2000, 2, 28, 0, 0);
    if ((value = t.MyGetCompareValue()) != -969120)
      TEST_FAILED("Value for 28.2.2000 00:00 should be -969120, not " + Convert(value));
  }

  {
    MyTime t(1963, 11, 1, 7, 15);
    if ((value = t.MyGetCompareValue()) != -20074605)
      TEST_FAILED("Value for 1.11.1963 7:15 should be -20074605, not " + Convert(value));
  }

  {
    MyTime t(1970, 5, 9, 2, 0);
    if ((value = t.MyGetCompareValue()) != -16646280)
      TEST_FAILED("Value for 9.5.1970 2:00 should be -16646280, not " + Convert(value));
  }

  {
    MyTime t(2048, 12, 24, 0, 59);
    if ((value = t.MyGetCompareValue()) != 24709019)
      TEST_FAILED("Value for 24.12.2048 0:59 should be 24709019, not " + Convert(value));
  }

  {
    MyTime t(2400, 2, 29, 0, 0);
    if ((value = t.MyGetCompareValue()) != 209412000)
      TEST_FAILED("Value for 29.2.2400 0:0 should be 209412000, not " + Convert(value));
  }

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * \brief Test DecodeCompareValue
 */
// ----------------------------------------------------------------------

void decodecomparevalue()
{
  using NFmiStringTools::Convert;

  MyTime t(2000, 1, 1);

  t.MyDecodeCompareValue(0);
  if (t != MyTime(2002, 1, 1))
    TEST_FAILED("Time for value 0 should be 1.1.2002 00:00");

  t.MyDecodeCompareValue(60);
  if (t != MyTime(2002, 1, 1, 1, 0))
    TEST_FAILED("Time for value 60 should be 1.1.2002 01:00");

  t.MyDecodeCompareValue(135);
  if (t != MyTime(2002, 1, 1, 2, 15))
    TEST_FAILED("Time for value 135 should be 1.1.2002 02:15");

  t.MyDecodeCompareValue(1440);
  if (t != MyTime(2002, 1, 2, 0, 0))
    TEST_FAILED("Time for value 1440 should be 2.1.2002 00:00");

  t.MyDecodeCompareValue(44640);
  if (t != MyTime(2002, 2, 1, 0, 0))
    TEST_FAILED("Time for value 44640 should be 1.2.2002 00:00");

  t.MyDecodeCompareValue(-60);
  if (t != MyTime(2001, 12, 31, 23, 0))
    TEST_FAILED("Time for value -60 should be 31.12.2001 23:00");

  t.MyDecodeCompareValue(-440640);
  if (t != MyTime(2001, 3, 1, 0, 0))
    TEST_FAILED("Time for value -440640 should be 3.1.2001 00:00");

  t.MyDecodeCompareValue(-442080);
  if (t != MyTime(2001, 2, 28, 0, 0))
    TEST_FAILED("Time for value -442080 should be 28.2.2001 00:00");

  t.MyDecodeCompareValue(-966240);
  if (t != MyTime(2000, 3, 1, 0, 0))
    TEST_FAILED("Time for value -966240 should be 1.3.2000 00:00");

  t.MyDecodeCompareValue(-967680);
  if (t != MyTime(2000, 2, 29, 0, 0))
    TEST_FAILED("Time for value -967680 should be 29.2.2000 00:00");

  t.MyDecodeCompareValue(-969120);
  if (t != MyTime(2000, 2, 28, 0, 0))
    TEST_FAILED("Time for value -969120 should be 28.2.2000 00:00");

  t.MyDecodeCompareValue(-20074605);
  if (t != MyTime(1963, 11, 1, 7, 15))
    TEST_FAILED("Time for value -20074605 should be 1.11.1963 7:15");

  t.MyDecodeCompareValue(-16646280);
  if (t != MyTime(1970, 5, 9, 2, 0))
    TEST_FAILED("Time for value -16646280 should be 9.5.1970 2:00");

  t.MyDecodeCompareValue(24709019);
  if (t != MyTime(2048, 12, 24, 0, 59))
    TEST_FAILED("Time for value 24709019 should be 24.12.2048 0:59");

  t.MyDecodeCompareValue(209412000);
  if (t != MyTime(2400, 2, 29, 0, 0))
    TEST_FAILED("Time for value 209412000 should be 29.2.2400 0:0");

  TEST_PASSED();
}

// ----------------------------------------------------------------------
/*!
 * The actual test suite
 */
// ----------------------------------------------------------------------
/*!
 * \brief A language without name tables (kChinese) must not read past the tables
 */
// ----------------------------------------------------------------------
/*!
 * \brief Test NFmiStaticTime::EpochTime() against timegm, also before 1970
 */
// ----------------------------------------------------------------------

void epochtime()
{
  // Explicit values
  if (NFmiTime(1970, 1, 1, 0, 0, 0).EpochTime() != 0)
    TEST_FAILED("1970-01-01 00:00:00 should be 0");
  if (NFmiTime(1969, 12, 31, 23, 59, 59).EpochTime() != -1)
    TEST_FAILED("1969-12-31 23:59:59 should be -1");
  if (NFmiTime(1900, 1, 1, 0, 0, 0).EpochTime() != -2208988800L)
    TEST_FAILED("1900-01-01 00:00:00 should be -2208988800");
  if (NFmiTime(2000, 2, 29, 12, 0, 0).EpochTime() != 951825600L)
    TEST_FAILED("2000-02-29 12:00:00 should be 951825600");

  // The first and last days of every month, which covers the leap day rules of 1900 and 2000
  for (short year = 1890; year <= 2110; year++)
    for (short month = 1; month <= 12; month++)
      for (short day : {short(1), NFmiTime::DaysInMonth(month, year)})
      {
        struct tm parts{};
        parts.tm_year = year - 1900;
        parts.tm_mon = month - 1;
        parts.tm_mday = day;
        parts.tm_hour = 13;
        parts.tm_min = 47;
        parts.tm_sec = 11;
        const time_t expected = ::timegm(&parts);
        const time_t epoch = NFmiTime(year, month, day, 13, 47, 11).EpochTime();
        if (epoch != expected)
          TEST_FAILED(std::to_string(year) + "-" + std::to_string(month) + "-" +
                      std::to_string(day) + ": expected " + std::to_string(expected) + ", got " +
                      std::to_string(epoch));
      }

  TEST_PASSED();
}

// ----------------------------------------------------------------------

void language_without_names()
{
  NFmiTime t(2024, 1, 1, 12, 0);  // a Monday

  std::string weekday = t.Weekday(kEnglish).CharPtr();
  if (weekday != "Monday")
    TEST_FAILED("English weekday of 2024-01-01 should be Monday, not " + weekday);

  // English names are used when the language has none
  weekday = t.Weekday(kChinese).CharPtr();
  if (weekday != "Monday")
    TEST_FAILED("Chinese weekday of 2024-01-01 should fall back to Monday, not '" + weekday + "'");

  std::string month = t.MonthName(kChinese).CharPtr();
  if (month != "January")
    TEST_FAILED("Chinese month of 2024-01-01 should fall back to January, not '" + month + "'");

  std::string str = t.ToStr("Wwww Nnnn kk", kChinese).CharPtr();
  if (str != "Monday January at")
    TEST_FAILED("Chinese ToStr should give 'Monday January at', not '" + str + "'");

  TEST_PASSED();
}

// ----------------------------------------------------------------------

class tests : public tframe::tests
{
  virtual const char* error_message_prefix() const { return "\n\t"; }
  void test(void)
  {
    TEST(daysinyear)
    TEST(getcomparevalue);
    TEST(decodecomparevalue);
    TEST(language_without_names);
    TEST(epochtime);
  }
};

}  // namespace NFmiTimeTest

//! The main program
int main(void)
{
  using namespace std;
  cout << endl << "NFmiTime tester" << endl << "===============" << endl;
  NFmiTimeTest::tests t;
  return t.run();
}

// ======================================================================
