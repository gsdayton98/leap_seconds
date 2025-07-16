//
// Created by Glen Dayton on 7/10/25.
//
#include "timeutil.hpp"

#include <array>
#include <cmath>




// Convert Gregorian calendar date to Julian Day Number
// See https://en.wikipedia.org/wiki/Julian_day#Converting_Gregorian_calendar_date_to_Julian_Day_Number
auto gregorianToJulian(const int year, const unsigned int month, const unsigned int day,
    const unsigned int hour, const int minute, const double second) -> julian_day_number {
    const auto m14_12 = static_cast<unsigned int>(std::trunc((month - 14.0)/12.0));
    return std::trunc(1461.0*(year + 4800.0 + m14_12)/4.0) +
      std::trunc(367.0*(month - 2.0 - 12.0* m14_12)/12.0) -
      std::trunc(3.0*std::trunc((year + 4900.0 + m14_12)/100.0)/4.0) + day - 32075.0
    + (hour- 12.0)/24.0 + minute/1440.0 + second/86400.0;
}

auto leapYear(const int year) -> bool {
    return year % 4 == 0 && (year % 100 != 0 || year % 400 == 0);
}


auto leapSeconds(const time_t t) -> int {
    static const std::array<time_t, 27> leapSecondDates = {
        1483239600,
        1435719600,
        1341111600,
        1230778800,
        1136084400,
        915159600,
        867726000,
        820465200,
        773031600,
        741495600,
        709959600,
        662698800,
        631162800,
        568004400,
        489034800,
        425876400,
        394340400,
        362804400,
        315543600,
        284007600,
        252471600,
        220935600,
        189313200,
        157777200,
        126241200,
        94705200,
        78807600
    };
    constexpr auto lenLeapSecondDates = static_cast<int>(leapSecondDates.size());
    if (t >= leapSecondDates[0]) return lenLeapSecondDates;
    if (t < leapSecondDates.back()) return 0;

    // Leap second dates are the second past the time the leap second was added.
    // Leap second dates are sorted from the most recent to the earlier ones.
    // Find the leap second date just before the specified time.
    int left = 0;
    int right = leapSecondDates.size() - 1;

    while (left < right && t != leapSecondDates[right])
    {
        auto mid = (left + right)/2;
        if (leapSecondDates[mid] <= t)
        {
            right = mid;
        } else
        {
            left = mid + 1;
        }

    }

    return lenLeapSecondDates - right;
}



auto modifiedJulianDate(const julian_day_number julianDate) -> julian_day_number {
    static constexpr julian_day_number julianDate0 = 2400000.5; // November 17, 1858
    return julianDate - julianDate0;
}


auto unixTime(const its_time_t its) -> time_t {
    // ITS epoch0 is 1 January 1900.
    static constexpr its_time_t its0 = 2'208'988'800; // 1 January 1970 in ITS seconds.
    return its + its0;
}



