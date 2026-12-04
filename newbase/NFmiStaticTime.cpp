// ======================================================================
/*!
 * \file NFmiStaticTime.cpp
 * \brief Implementation of class NFmiStaticTime.cpp
 */
// ======================================================================
/*!
 * \class NFmiStaticTime
 *
 * Undocumented
 */
// ======================================================================

#include "NFmiStaticTime.h"
#include "NFmiLocalZone.h"
#include "NFmiValueString.h"
#include <macgyver/DateTime.h>
#include <macgyver/Exception.h>
#include <chrono>
#include <ctime>
#include <string>

struct tm;

using namespace std;

// ----------------------------------------------------------------------
/*!
 * Void constructor
 */
// ----------------------------------------------------------------------

NFmiStaticTime::NFmiStaticTime() : fYear(), fMonth(), fDay(), fHour(), fMin(), fSec()
{
  try
  {
    _setCurrent();
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Copy constructor
 *
 * \param from The other object being copied
 *
 * \todo Should use initialization list instead of regular code
 */
// ----------------------------------------------------------------------

NFmiStaticTime::NFmiStaticTime(const NFmiStaticTime& from)
    : fYear(), fMonth(), fDay(), fHour(), fMin(), fSec()
{
  try
  {
    fYear = from.fYear;
    fMonth = from.fMonth;
    fDay = from.fDay;
    fHour = from.fHour;
    fMin = from.fMin;
    fSec = from.fSec;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Constructor
 *
 * \param year Undocumented
 * \param month Undocumented
 * \param day Undocumented
 */
// ----------------------------------------------------------------------

NFmiStaticTime::NFmiStaticTime(const short year, const short month, const short day)
    : fYear(), fMonth(), fDay(), fHour(), fMin(), fSec()
{
  try
  {
    SetDate(year, month, day);
    SetTime(0, 0, 0);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Constructor
 *
 * \param year Undocumented
 * \param month Undocumented
 * \param day Undocumented
 * \param hour Undocumented
 * \param minute Undocumented
 * \param sec Undocumented
 * \todo This can be combined with the previous constructor
 *
 */
// ----------------------------------------------------------------------

NFmiStaticTime::NFmiStaticTime(const short year,
                               const short month,
                               const short day,
                               const short hour,
                               const short minute,
                               const short sec)
    : fYear(), fMonth(), fDay(), fHour(), fMin(), fSec()
{
  try
  {
    SetDate(year, month, day);
    SetTime(hour, minute, sec);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Constructor
 *
 * \param theTime Undocumented
 * \param fMakeLocal Undocumented
 */
// ----------------------------------------------------------------------

NFmiStaticTime::NFmiStaticTime(time_t theTime, bool fMakeLocal)
    : fYear(), fMonth(), fDay(), fHour(), fMin(), fSec()
{
  try
  {
    if (fMakeLocal)
      _set2CurrentLocalTime(theTime);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 *
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::_setCurrent()
{
  try
  {
    // codechecker_intentional [optin.cplusplus.VirtualCall] intended in construction
    struct tm xTime = GetSystemTime();

    SetYear(static_cast<short>(xTime.tm_year + 1900));
    SetMonth(static_cast<short>(xTime.tm_mon + 1));
    SetDay(static_cast<short>(xTime.tm_mday));
    SetHour(static_cast<short>(xTime.tm_hour));
    SetMin(static_cast<short>(xTime.tm_min));
    SetSec(static_cast<short>(xTime.tm_sec));
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theTime Undocumented
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::_set2CurrentLocalTime(time_t theTime)
{
  try
  {
    const struct tm xTime = NFmiLocalZone::LocalTime(theTime);

    SetYear(static_cast<short>(xTime.tm_year + 1900));
    SetMonth(static_cast<short>(xTime.tm_mon + 1));
    SetDay(static_cast<short>(xTime.tm_mday));
    SetHour(static_cast<short>(xTime.tm_hour));
    SetMin(static_cast<short>(xTime.tm_min));
    SetSec(static_cast<short>(xTime.tm_sec));
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \return Undocumented
 */
// ----------------------------------------------------------------------

struct tm NFmiStaticTime::GetSystemTime()
{
  try
  {
    time_t t = 0;
    static_cast<void>(time(&t));
    const struct tm ret = NFmiLocalZone::LocalTime(t);
    return ret;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Assignment operator
 *
 * \param from The other object being copied
 * \return The object assigned to
 */
// ----------------------------------------------------------------------

NFmiStaticTime &NFmiStaticTime::operator=(const NFmiStaticTime &from)
{
  if (&from == this)
    return *this;
  try
  {
    fYear = from.fYear;
    fMonth = from.fMonth;
    fDay = from.fDay;
    fHour = from.fHour;
    fMin = from.fMin;
    fSec = from.fSec;
    return *this;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param aFmiTest Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiStaticTime::IsEqual(const NFmiSortable &aFmiTest) const
{
  try
  {
    if (GetYear() != (static_cast<const NFmiStaticTime *>(&aFmiTest))->GetYear())
      return false;

    if (GetMonth() != (static_cast<const NFmiStaticTime *>(&aFmiTest))->GetMonth())
      return false;

    if (GetDay() != (static_cast<const NFmiStaticTime *>(&aFmiTest))->GetDay())
      return false;

    if (GetHour() != (static_cast<const NFmiStaticTime *>(&aFmiTest))->GetHour())
      return false;

    if (GetMin() != (static_cast<const NFmiStaticTime *>(&aFmiTest))->GetMin())
      return false;

    if (GetSec() != (static_cast<const NFmiStaticTime *>(&aFmiTest))->GetSec())
      return false;

    return true;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param aFmiTest Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

bool NFmiStaticTime::IsLessThan(const NFmiSortable &aFmiTest) const
{
  try
  {
    if (GetYear() > (static_cast<const NFmiStaticTime *>(&aFmiTest))->GetYear())
      return false;

    if (GetYear() < (static_cast<const NFmiStaticTime *>(&aFmiTest))->GetYear())
      return true;

    if (GetMonth() > (static_cast<const NFmiStaticTime *>(&aFmiTest))->GetMonth())
      return false;

    if (GetMonth() < (static_cast<const NFmiStaticTime *>(&aFmiTest))->GetMonth())
      return true;

    if (GetDay() > (static_cast<const NFmiStaticTime *>(&aFmiTest))->GetDay())
      return false;

    if (GetDay() < (static_cast<const NFmiStaticTime *>(&aFmiTest))->GetDay())
      return true;

    if (GetHour() > (static_cast<const NFmiStaticTime *>(&aFmiTest))->GetHour())
      return false;

    if (GetHour() < (static_cast<const NFmiStaticTime *>(&aFmiTest))->GetHour())
      return true;

    if (GetMin() > (static_cast<const NFmiStaticTime *>(&aFmiTest))->GetMin())
      return false;

    if (GetMin() < (static_cast<const NFmiStaticTime *>(&aFmiTest))->GetMin())
      return true;

    if (GetSec() < (static_cast<const NFmiStaticTime *>(&aFmiTest))->GetSec())
      return true;

    return false;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 *
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::SetMissing()
{
  fYear = 0;
}
// ----------------------------------------------------------------------
/*!
 *
 */
// ----------------------------------------------------------------------

bool NFmiStaticTime::IsMissing() const
{
  return fYear == 0;
}
// ----------------------------------------------------------------------
/*!
 * \param year Undocumented
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::SetYear(const short year)
{
  try
  {
    fYear = year;
    if (fYear < 100)
      fYear += 1900;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param month Undocumented
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::SetMonth(const short month)
{
  try
  {
    if (month >= 1 && month <= 12)
      fMonth = month;
    else
      fMonth = 0;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param day Undocumented
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::SetDay(const short day)
{
  try
  {
    if (day >= 1 && day <= 31)
      fDay = day;
    else
      fDay = 0;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param hour Undocumented
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::SetHour(const short hour)
{
  try
  {
    if (hour >= 0 && hour <= 23)
      fHour = hour;
    else
      fHour = 0;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param minute Undocumented
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::SetMin(const short minute)
{
  try
  {
    if (minute >= 0 && minute <= 59)
      fMin = minute;
    else
      fMin = 0;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param sec Undocumented
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::SetSec(const short sec)
{
  try
  {
    if (sec >= 0 && sec <= 59)
      fSec = sec;
    else
      fSec = 0;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param year Undocumented
 * \param month Undocumented
 * \param day Undocumented
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::SetDate(const short year, const short month, const short day)
{
  try
  {
    SetYear(year);
    SetMonth(month);
    SetDay(day);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param year Undocumented
 * \param month Undocumented
 * \param day Undocumented
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::GetDate(short &year, short &month, short &day) const
{
  try
  {
    year = GetYear();
    month = GetMonth();
    day = GetDay();
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param hour Undocumented
 * \param minute Undocumented
 * \param sec Undocumented
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::SetTime(const short hour, const short minute, const short sec)
{
  try
  {
    SetHour(hour);
    SetMin(minute);
    SetSec(sec);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param hour Undocumented
 * \param minute Undocumented
 * \param sec Undocumented
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::GetTime(short &hour, short &minute, short &sec) const
{
  try
  {
    hour = GetHour();
    minute = GetMin();
    sec = GetSec();
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 *
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::ReadDateTime()  // testausfunktio!!!!
{
  try
  {
    short y = 0;
    short m = 0;
    short d = 0;
    short h = 0;
    std::cout << " Input date 'yy mm dd hh': ";
    std::cin >> y >> m >> d >> h;
    SetDate(y, m, d);
    SetTime(h, 0, 0);
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 *
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::XPrint() const  // testausfunktio!!!!
{
  try
  {
    Print();
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param str Undocumented
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::XPrint(const char *str) const  // testausfunktio!!!!
{
  try
  {
    std::cout << str << ": ";
    XPrint();
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// bool FromStr(const NFmiString theTimeString);

// ----------------------------------------------------------------------
/*!
 * \param theTimeString Undocumented
 * \param theTimeMask Undocumented
 * \todo theTimeString should be a const reference
 * BUG: ei toimi esim. kDDHHMM vakion kanssa, koska siirtymää ei lasketa oikein.
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::FromStr(const NFmiString& theTimeString, const unsigned long theTimeMask)
{
  try
  {
    unsigned short theYearStep = 0;

    if (kShortYear & theTimeMask)
    {
      theYearStep = 2;
      SetYear(static_cast<short>(NFmiValueString(theTimeString.GetChars(1, theYearStep))));
    }
    else if (kLongYear & theTimeMask)
    {
      theYearStep = 4;
      SetYear(static_cast<short>(NFmiValueString(theTimeString.GetChars(1, theYearStep))));
    }

    if (kMonth & theTimeMask)
      SetMonth(static_cast<short>(NFmiValueString(theTimeString.GetChars((theYearStep + 1), 2))));

    if (kDay & theTimeMask)
      SetDay(static_cast<short>(NFmiValueString(theTimeString.GetChars(theYearStep + 3, 2))));

    if (kHour & theTimeMask)
      SetHour(static_cast<short>(NFmiValueString(theTimeString.GetChars(theYearStep + 5, 2))));

    if (kMinute & theTimeMask)
      SetMin(static_cast<short>(NFmiValueString(theTimeString.GetChars(theYearStep + 7, 2))));

    if (kSecond & theTimeMask)
      SetSec(static_cast<short>(NFmiValueString(theTimeString.GetChars(theYearStep + 9, 2))));
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \param theTimeMask Undocumented
 * \return Undocumented
 */
// ----------------------------------------------------------------------

NFmiString NFmiStaticTime::ToStr(const unsigned long theTimeMask) const
{
  try
  {
    NFmiValueString theString;

    if (kShortYear & theTimeMask)
      theString += NFmiValueString(GetYear(), "%02d").GetChars(3, 2);
    else if (kLongYear & theTimeMask)
      theString += NFmiValueString(GetYear(), "%04d");

    if (kMonth & theTimeMask)
      theString += NFmiValueString(GetMonth(), "%02d");

    if (kDay & theTimeMask)
      theString += NFmiValueString(GetDay(), "%02d");

    if (kHour & theTimeMask)
      theString += NFmiValueString(GetHour(), "%02d");

    if (kMinute & theTimeMask)
      theString += NFmiValueString(GetMin(), "%02d");

    if (kSecond & theTimeMask)
      theString += NFmiValueString(GetSec(), "%02d");

    // NOLINTNEXTLINE(cppcoreguidelines-slicing): only the formatted text is wanted
    return theString;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 *
 */
// ----------------------------------------------------------------------

void NFmiStaticTime::Print() const  // testausfunktio!!!!
{
  try
  {
    std::cout << fDay << "." << fMonth << "." << fYear << " " << fHour << ":" << fMin << ":"
              << fSec;  //<< "\n";
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Write the object to the given output stream
 *
 * \param oStream The output stream to write to
 * \result The output stream written to
 */
// ----------------------------------------------------------------------

std::ostream &NFmiStaticTime::Write(std::ostream &oStream) const
{
  try
  {
    oStream.width(2);
    oStream.fill('0');
    oStream << GetDay() << ".";
    oStream.width(2);
    oStream.fill('0');
    oStream << GetMonth() << "." << GetYear() << " ";
    oStream.width(2);
    oStream.fill('0');
    oStream << GetHour() << ":";
    oStream.width(2);
    oStream.fill('0');
    oStream << GetMin() << ":";
    oStream.width(2);
    oStream.fill('0');
    oStream << GetSec();
    return oStream;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * Convert a UTC tm to UTC time_t
 *
 * Unlike timegm this takes no locks. Times before 1970 give negative
 * values. Months outside 0-11 roll over to the adjacent years, and the
 * other fields are simply added without range checks.
 *
 * \param t The UTC time as a tm struct
 * \return The UTC time as a time_t
 */
// ----------------------------------------------------------------------

::time_t NFmiStaticTime::my_timegm(struct ::tm *t)
{
  try
  {
    long month = t->tm_mon;  // 0-11 after normalization
    long year = t->tm_year + 1900L;
    year += month / 12;
    month %= 12;
    if (month < 0)
    {
      month += 12;
      --year;
    }

    const date::sys_days first_of_month =
        date::year(static_cast<int>(year)) / date::month(static_cast<unsigned int>(month + 1)) / 1;

    const std::chrono::seconds epoch = first_of_month.time_since_epoch() +
                                       date::days(t->tm_mday - 1) + std::chrono::hours(t->tm_hour) +
                                       std::chrono::minutes(t->tm_min) +
                                       std::chrono::seconds(t->tm_sec);

    return static_cast<time_t>(epoch.count());
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ----------------------------------------------------------------------
/*!
 * \brief Return the time as system time_t
 */
// ----------------------------------------------------------------------

::time_t NFmiStaticTime::EpochTime() const
{
  try
  {
    // The UTC time
    struct ::tm utc{};
    utc.tm_sec = fSec;
    utc.tm_min = fMin;
    utc.tm_hour = fHour;
    utc.tm_mday = fDay;
    utc.tm_mon = fMonth - 1;     // tm months start from 0
    utc.tm_year = fYear - 1900;  // tm years start from 1900
    utc.tm_wday = -1;
    utc.tm_yday = -1;
    utc.tm_isdst = -1;

    ::time_t epochtime = NFmiStaticTime::my_timegm(&utc);  // timegm is a GNU extension
    return epochtime;
  }
  catch (...)
  {
    throw Fmi::Exception::Trace(BCP, "Operation failed!");
  }
}

// ======================================================================
