//
// Created by Glen Dayton on 7/10/25.
//
#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MAIN
#define BOOST_TEST_MODULE Test timeutil
#include <boost/test/unit_test.hpp>
#include "timeutil.hpp"

BOOST_AUTO_TEST_CASE(test_timeutil) {
    auto jd = gregorianToJulian(2025, 7, 10, 12, 0, 0);
    BOOST_CHECK_CLOSE_FRACTION(jd, 2460867.0, 1.0e-5); // From https://aa.usno.navy.mil/data/JulianDate
}


BOOST_AUTO_TEST_CASE(test_modifiedjuliandate) {
    auto mjd = modifiedJulianDate(2460867.0);
    BOOST_CHECK_CLOSE_FRACTION(mjd, 60866.5, 1.0e-5); // From https://aa.usno.navy.mil/data/JulianDate
}

BOOST_AUTO_TEST_CASE(test_leapyear) {
    BOOST_CHECK(!leapYear(2025));
    BOOST_CHECK(leapYear(2024));
    BOOST_CHECK(leapYear(2000));
    BOOST_CHECK(!leapYear(1900));
}

BOOST_AUTO_TEST_CASE(test_leapseconds) {
    struct TestCase {
        tm dt;
        int expected;
    };
    TestCase testCases[] = { // NOLINT(*-avoid-c-arrays)
        {.dt={.tm_year=125, .tm_mon=6, .tm_mday=16, .tm_hour=0, .tm_min = 0, .tm_sec=0, .tm_isdst=0, .tm_gmtoff=0}, .expected=27},
        {.dt={ .tm_year=116,.tm_mon=11, .tm_mday=31, .tm_hour=0, .tm_min = 0, .tm_sec=0, .tm_isdst=0, .tm_gmtoff=0}, .expected=26},
        {.dt={.tm_year=94, .tm_mon=05, .tm_mday=30}, .expected=18},
        {.dt={.tm_year=94, .tm_mon=05, .tm_mday=30, .tm_hour=23, .tm_min = 59, .tm_sec=59, .tm_isdst=0, .tm_gmtoff=0}, .expected=18},
        {.dt={.tm_year=94, .tm_mon=06, .tm_mday=1}, .expected=19},

    };
    for (auto testCase : testCases)
    {
        auto t = mktime(&testCase.dt);
        BOOST_CHECK_EQUAL(leapSeconds(t), testCase.expected);
    }
}