// PROBLEM 4: checks. Provided, don't edit. Instructions are in stats.h and stats.cpp.

#include "stats.h"
#include "stats.h" // on purpose: tests your header guard

#include <iostream>
#include <string_view>

// Same names as your hidden state, on purpose.
int g_total{ 1 };
int g_count{ 2 };
int g_min{ 3 };
int g_max{ 4 };

void check(bool passed, std::string_view label)
{
    std::cout << (passed ? "  ok    " : "  FAIL  ") << label << '\n';
}

int main()
{
    check(Stats::toDegrees(23450) == 23.45, "toDegrees");
    check(Stats::count() == 0, "count starts at 0");

    check(Stats::add(-3) && Stats::add(-4), "add accepts good readings");
    check(Stats::count() == 2, "count");
    check(Stats::min() == -4, "min");
    check(Stats::max() == -3, "max, all negative");
    check(Stats::average() == -3.5, "average, negative and not whole");

    std::cout << "  expect: rejected #1: 70 degrees\n  got:    ";
    check(!Stats::add(70000), "add rejects above max");
    check(Stats::count() == 2 && Stats::max() == -3, "rejected reading ignored");
    check(Stats::add(Stats::maxReading) && Stats::add(Stats::minReading), "limits are accepted");

    Stats::reportRejections = false;
    check(!Stats::add(-50001), "add rejects below min (should print nothing)");
    Stats::reportRejections = true;

    Stats::reset();
    check(Stats::count() == 0, "reset");
    std::cout << "  expect: rejected #3: -60.5 degrees\n  got:    ";
    Stats::add(-60500);

    for (int i{ 0 }; i < 1'000'000; ++i)
        Stats::add(Stats::maxReading);
    check(Stats::count() == 1'000'000, "count, a million readings");
    check(Stats::min() == 50000, "min after reset");
    check(Stats::average() == 50000.0, "average, a million readings");

    check(g_total == 1 && g_count == 2 && g_min == 3 && g_max == 4, "main's own globals untouched");
    return 0;
}