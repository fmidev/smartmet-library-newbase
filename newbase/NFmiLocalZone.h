// ======================================================================
/*!
 * \file NFmiLocalZone.h
 * \brief Local time zone conversions without the global lock of libc
 */
// ======================================================================

#pragma once

#include <ctime>

namespace NFmiLocalZone
{
//! The UTC offset and the daylight saving time state at some instant
struct Info
{
  long offset = 0;     //!< local time - UTC in seconds
  bool isdst = false;  //!< true if daylight saving time is in effect
};

//! Local standard time - UTC in seconds, the libc variable timezone with the opposite sign
long StandardOffset();

//! The UTC offset and the daylight saving time state at the given instant
Info InfoAt(std::time_t theTime);

//! Replacement for localtime_r. tm_zone is not set.
struct tm LocalTime(std::time_t theTime);

//! Replacement for gmtime_r
struct tm UtcTime(std::time_t theTime);

//! The local time zone is resolved only once, call this after changing TZ and calling tzset()
void Reset();

}  // namespace NFmiLocalZone

// ======================================================================
