// PROBLEM 4: RUNNING STATS MODULE     (header side)
// (namespaces, linkage, extern, inline, static locals, numeric conversions)
//
// A thermometer produces millions of int readings, in thousandths of a degree
// (23450 means 23.45 degrees). You want count, min, max and average without
// storing the readings.
//
// Three files:
//   stats.h          what other files are allowed to see   (you write)
//   stats.cpp        how it works, plus the hidden state   (you write)
//   stats_main.cpp   the checks                            (provided, don't edit)
//
// Compile (it won't compile or link until you've written the module):
//   g++ -std=c++20 -Wall -Wextra -g -fsanitize=address,undefined stats_main.cpp stats.cpp -o stats && ./stats
//
// WRITE IN THIS FILE, everything inside a namespace named Stats:
//
//   1. A header guard (that part goes outside the namespace).
//
//   2. Constants minReading = -50000 and maxReading = 50000. Both .cpp files use
//      them, and there must be only one copy of each in the whole program.
//
//   3. toDegrees(reading): takes an int, returns a double. 23450 gives 23.45.
//      It's one line and both .cpp files call it, so put its full definition here,
//      not just a declaration.
//
//   4. A forward declaration of a bool variable named reportRejections. It's
//      defined in stats.cpp, and stats_main.cpp turns it on and off.
//
//   5. Declarations of these functions, defined in stats.cpp:
//        add(reading)   returns bool. If the reading is outside
//                       minReading to maxReading, ignore it and return false.
//        count()        returns std::size_t
//        min()          returns int
//        max()          returns int
//        average()      returns double
//        reset()        forgets all readings

// ---- YOUR CODE ----
#ifndef STATS_H
#define STATS_H
#include<cstddef>
namespace Stats{
   

    inline constexpr int minReading = -50000;
    inline constexpr int maxReading = 50000;
    inline double toDegrees(int reading){
        return (static_cast<double>(reading) / 1000);
    }
    extern bool reportRejections;       // extern and inline both give one variable shared across files.
    bool add(int reading);              // inline constexpr also lets every file see the value, so it can be used in
    std::size_t count();                // constant expressions and constant propagation.
    int min();
    int max();
    double average();
    void reset();
}
#endif