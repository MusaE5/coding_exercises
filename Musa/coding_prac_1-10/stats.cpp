// PROBLEM 4: RUNNING STATS MODULE     (implementation side)
//
//   1. The state: g_total, g_count, g_min and g_max. Use exactly those names.
//      Nothing outside this file may see them. stats_main.cpp has its own globals
//      with the same names, so if yours are visible, the linker will complain.
//      You MUST use an unnamed namespace.
//      Choose g_total's type by working out the largest total for a million readings.
//
//   2. The definition of reportRejections, starting as true.
//
//   3. A helper function, also hidden from other files, that add() calls for each
//      rejected reading. If reportRejections is true, it prints for example:
//          rejected #1: 70 degrees
//      The number counts every rejection since the program started, including
//      ones that weren't printed. reset() doesn't affect it. You MUST keep that
//      counter in a static local variable, not a global. What does that protect
//      you from?
//
//   4. The functions declared in stats.h.
//      - min(), max() and average() make no sense with zero readings. assert it.
//      - average() has two traps. One gives you a rounded answer. The other gives
//        you a huge positive number when the total is negative.
//
// AFTER THE CHECKS PASS, break it on purpose, one at a time. Predict each result
// first, and note whether the compiler or the linker complains:
//   a. Remove what makes toDegrees legal to define in the header.
//   b. Move the g_ variables out of the unnamed namespace.
//   c. Remove the extern from stats.h.
//
// YOUR ANSWERS:

// ---- YOUR CODE ----
#include "stats.h"
#include <cstdint>
#include <algorithm>
#include <iostream>
#include <cassert>
 //g_total, g_count, g_min and g_max.  g_total's type by working out the largest total for a million readings.
 static std::int64_t g_total{};
 static std::size_t g_count{};

 static int g_min{};
 static int g_max{};

 static void reportRejected(int reading){
    static std::int64_t rejections{};
    ++rejections;
    if(Stats::reportRejections){
        std::cout<<"rejected #"<<rejections<<": "<<Stats::toDegrees(reading)<<" degrees\n";
    }
}
namespace Stats{
    bool reportRejections{true}; // global variables have extern linkage by default, unless static
    bool add(int reading){
        if(reading>maxReading || reading<minReading){
            reportRejected(reading);
            return false;
        }
        else{
            g_total += reading;
            if(g_count == 0){
                g_min = reading;
                g_max = reading;
            }
            else{
            g_min = std::min(g_min, reading);
            g_max = std::max(g_max, reading);
            }
            g_count++;
            return true;

        }
       
    }
    int min(){
        assert(g_count != 0 && "No readings yet");
        return g_min;
    }
    int max(){
        assert(g_count != 0 && "No readings yet");
        return g_max;
    }
    double average(){
        assert(g_count != 0 && "No readings yet");
        return static_cast<double>(g_total) / (g_count);
    }
    std::size_t count(){
        return g_count;
    }
    void reset(){
        g_count = 0;
        g_total = 0;
    }
}
