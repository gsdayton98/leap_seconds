#include <algorithm>
#include <cstdlib>
#include <iostream>

// ITS (NIST Internet Time Service) provides UTC number of seconds since 1 January 1900 via NTP (Network Time Protocol),
// except NTP cannot represent leap seconds. ITS pauses its clock for leap seconds, so the 23:59:59 and 23:59:60 have
// the same label of 23:59:59. Naive computer systems calculate a difference of time stamps as 1 second, rather than 2
// seconds.
// See https://www.nist.gov/pml/time-and-frequency-division/time-distribution/internet-time-service-its .
//
// Unix/Linux time starts at 1 January 1970. Unix/Linux time does not count leap seconds but is usually synchronized to
// ITS.
// See https://en.wikipedia.org/wiki/Unix_time .
//
// From https://www.nist.gov/pml/time-and-frequency-division/time-realization/leap-seconds:
// Date       MJD added cumulative
// 1972-06-30 41498 1  1
// 1972-12-31 41682 1  2
// 1973-12-31 42047 1  3
// 1974-12-31 42412 1  4
// 1975-12-31 42777 1  5
// 1976-12-31 43143 1  6
// 1977-12-31 43508 1  7
// 1978-12-31 43873 1  8
// 1979-12-31 44238 1  9
// 1981-06-30 44785 1 10
// 1982-06-30 45150 1 11
// 1983-06-30 45515 1 12
// 1985-06-30 46246 1 13
// 1987-12-31 47160 1 14
// 1989-12-31 47891 1 15
// 1990-12-31 48256 1 16
// 1992-06-30 48803 1 17
// 1993-06-30 49168 1 18
// 1994-06-30 49533 1 19
// 1995-12-31 50082 1 20
// 1997-06-30 50629 1 21
// 1998-12-31 51178 1 22
// 2005-12-31 53735 1 23
// 2008-12-31 54831 1 24
// 2012-06-30 56108 1 25
// 2015-06-30 57203 1 26
// 2016-12-31 57753 1 27
#include <iterator>
#include <ranges>
#include <vector>
#include "timeutil.hpp"

// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
auto main(int, char**) -> int {
    struct leap_second_info {
        int year;
        int month;
        int day;
    };
    leap_second_info leap_second_dates[] = { // NOLINT(*-avoid-c-arrays)
        {.year=1972, .month=06, .day=30},
        {.year=1972, .month=12, .day=31},
        {.year=1973, .month=12, .day=31},
        {.year=1974, .month=12, .day=31},
        {.year=1975, .month=12, .day=31},
        {.year=1976, .month=12, .day=31},
        {.year=1977, .month=12, .day=31},
        {.year=1978, .month=12, .day=31},
        {.year=1979, .month=12, .day=31},
        {.year=1981, .month=06, .day=30},
        {.year=1982, .month=06, .day=30},
        {.year=1983, .month=06, .day=30},
        {.year=1985, .month=06, .day=30},
        {.year=1987, .month=12, .day=31},
        {.year=1989, .month=12, .day=31},
        {.year=1990, .month=12, .day=31},
        {.year=1992, .month=06, .day=30},
        {.year=1993, .month=06, .day=30},
        {.year=1994, .month=06, .day=30},
        {.year=1995, .month=12, .day=31},
        {.year=1997, .month=06, .day=30},
        {.year=1998, .month=12, .day=31},
        {.year=2005, .month=12, .day=31},
        {.year=2008, .month=12, .day=31},
        {.year=2012, .month=06, .day=30},
        {.year=2015, .month=06, .day=30},
        {.year=2016, .month=12, .day=31}
    };

    try {
        std::vector<time_t> leapDates;

        for (auto [year, month, day] : leap_second_dates)
        {
            tm tm{};
            tm.tm_year = year - 1900;
            tm.tm_mon = month - 1;
            tm.tm_mday = day;
            tm.tm_hour = 23;
            tm.tm_min = 59;
            tm.tm_sec = 59;
            tm.tm_isdst = 0;
            tm.tm_gmtoff = 0;
            leapDates.push_back(mktime(&tm) + 1);
        }
        std::ranges::copy(std::ranges::reverse_view(leapDates), std::ostream_iterator<time_t>(std::cout, "\n"));
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}