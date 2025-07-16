//
// Created by Glen Dayton on 7/10/25.
//

#ifndef TIMEUTIL_HPP
#define TIMEUTIL_HPP
#include <ctime>

using its_time_t = int64_t;  /// Number of seconds since 1 January 1900
using julian_day_number = double; /// Number of days since noon, November 24, 4714 BCE, in the proleptic Gregorian calendar

/// Convert a Gregorian calendar date to Julian Day Number
auto gregorianToJulian(int year, unsigned int month, unsigned int day,
    unsigned int hour, int minute, double second) -> julian_day_number;

/// Number of leap seconds since 1972. The first leap second was added 1972-06-30 23:59:60.
/// Theoretically, negative leap seconds can be added, even though it has never happened.
auto leapSeconds(time_t t) -> int;

/// Determine if the specified year is a leap year
auto leapYear(int year) -> bool;

/// Return number of days since // November 17, 1858
auto modifiedJulianDate(julian_day_number julianDate) -> double;

#endif //TIMEUTIL_HPP
