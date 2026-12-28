// C++ EXERCISES, problems 1-3  (problem 4 is in stats.h, stats.cpp, stats_main.cpp)
//
// Compile:
//   g++ -std=c++20 -Wall -Wextra -g -fsanitize=address,undefined exercises.cpp -o exercises && ./exercises
//
// How this works:
//   - The comments tell you what to write. Write it in the "YOUR CODE" spots.
//   - The checks for each problem are switched off. When you're ready to test a
//     problem, uncomment its #define below. Until then the file compiles as is.
//   - Function names and parameter order are given, because the checks call them.
//     Types are only given where noted. Otherwise, choosing them is part of the exercise.

 #define PROBLEM_1
 #define PROBLEM_2
 #define PROBLEM_3
 #define PROBLEM_3_CONSOLE

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <string>
#include <string_view>
#include <cstdint>
#include <vector>
// Provided. Prints whether a check passed.
void check(bool passed, std::string_view label)
{
    std::cout << (passed ? "  ok    " : "  FAIL  ") << label << '\n';
}

// ============================================================================
// PROBLEM 1: LOG PARSER                        (string_view, string, lifetimes)
// ============================================================================
//
// Real log files can be gigabytes. If every field you look at gets copied into a
// new std::string, the parser spends most of its time allocating memory. The text
// already exists, so you only need to point at pieces of it.
//
// Each line has 4 fields separated by '|', with messy spacing:
//     level | source | message | key=value pairs separated by single spaces
//
// RULE: in parts A to C, no std::string anywhere. The checks compare memory
// addresses, so they'll catch a copy.
//
// Useful string_view members: find, substr, remove_prefix, remove_suffix, empty.
// find returns std::string_view::npos when there's no match.
// Useful string_view members. For all examples: std::string_view v{ "banana" };
//
//   v.size()            6
//   v.empty()           false. True only when size() is 0.
//   v[0]                'b'. Undefined behavior if the index is out of range.
//   v.front()           'b', the first character. Undefined behavior if v is empty.
//   v.back()            'a', the last character.  Undefined behavior if v is empty.
//   v.data()            Pointer to the first character.
//
//   v.find('n')         2, the index of the first match (a std::size_t)
//   v.find('n', 3)      4, starts searching at index 3
//   v.find("nan")       2, works with text too
//   v.find('z')         std::string_view::npos, meaning "not found".
//                       Check for this before using the result as an index.
//
//   v.substr(2)         "nana", from index 2 to the end
//   v.substr(2, 3)      "nan", 3 characters starting at index 2
//                       Returns a new view. v doesn't change.
//                       A start index past size() throws an exception.
//                       A count that's too big just stops at the end.
//
//   v.remove_prefix(2)  v itself becomes "nana". Returns nothing.
//   v.remove_suffix(1)  v itself loses its last character. Returns nothing.
//                       Undefined behavior if you remove more than size().
//
//   std::string_view{}  An empty view.
constexpr std::string_view LOG{
    "ERROR | net   | timeout after 30s | errcode=7 code=504 host=db1\n"
    "INFO | auth | user logged in | host=web2 user=sam\n"
    "ERROR |  disk | volume /data is full | code=28 host=db1\n"
    "WARN | net | slow response | ms=900 host=web2\n" };

// PART A
//   before(text, delim)  Everything before the first delim.
//                        If delim isn't there, all of text.
//   after(text, delim)   Everything after the first delim.
//                        If delim isn't there, an empty view.
//   trim(text)           text without leading and trailing spaces.
//                        Must handle text that is empty or only spaces.
//
// PART B
//   getField(line, index)   Field number index (0 = level), trimmed.
//                           An empty view if the line has no such field.
//
// PART C
//   getValue(line, key)     The value for key, from the last field.
//                           getValue(line 1, "host") is "db1".
//                           An empty view if the key isn't there.
//                           Look closely at line 1 before you just use find(key).
//
// PART D
//   buildReport(log, level)  Goes through every line and joins "source: message"
//                            for the lines with that level, separated by "; ".
//                            For "ERROR":
//                            "net: timeout after 30s; disk: volume /data is full"
//                            This text doesn't exist anywhere inside LOG. What does
//                            that mean for the return type?

// ---- YOUR CODE ----
std::string_view before(std::string_view text, char delim){
    size_t position{text.find(delim)};
    if(position == std::string_view::npos){
        return text;
    }
    else{
        return text.substr(0, position);
    }

}

std::string_view after(std::string_view text, char delim){
    size_t position{text.find(delim)};
    if(position == std::string_view::npos){
        std::string_view sv{};
        return sv;
    }
    else{
        return text.substr(position+1);
    }
}

std::string_view trim(std::string_view text){
    while(!text.empty() && (text.front() == ' ')){ // ordering matter,s if text.front() runs while empty, UB
        text.remove_prefix(1);
    }

    while(!text.empty() && (text.back() == ' ')){
        text.remove_suffix(1);
       
    }
    return text;
}
std::string_view getFieldV2(std::string_view line, std::size_t index){
    for(size_t i = 0; i<index; ++i){
        line = after(line, '|');
    }

    return trim(before(line, '|'));
    
}


std::string_view getField(std::string_view line, std::size_t index){
    std::vector<size_t> sections;
    for(size_t i = 0; i<line.size(); ++i){
        if(line[i] == '|'){
            sections.push_back(i);
        }
    }
    if(index > sections.size() || (sections.empty() && index!=0)){ 
        return {};
    
    }
    else if(sections.empty() && index == 0){  //case where there is no dellimeter but there is a string
        return trim(line);
    }
    else if(index == 0){
        return trim(line.substr(0, sections[0]));
    }
    else if(index == sections.size()){
        return trim(line.substr(sections.back()+1));
    }
    else{
        return trim(line.substr(sections[index-1] +1, (sections[index] - sections[index-1] -1)));
    }
}

std::string_view getValue(std::string_view line, std::string_view key){
    const char delim = '=';
    const char space = ' ';
    std::string_view field = getFieldV2(line, 3);

    while(!field.empty()){
        std::string_view pair = before(field, space);

        if(before(pair, delim) == key){
            return after(pair, delim);
        }
        
        field = after(field, space);
        
    }
    return {};

}

std::string buildReport(std::string_view text, std::string_view level){
    const char delim = '\n';
    std::string result{};
    while(!text.empty()){
        std::string_view line {before(text, delim)};
        if(trim(getFieldV2(line, 0)) != level){
            text = after(text, delim);
            continue;
        }
        std::string_view source {trim(getFieldV2(line, 1))};
        std::string_view message {trim(getFieldV2(line, 2))};
        if(!result.empty()){
            result += "; ";
        }
        result += source;
        result += ": ";
        result += message;
        text = after(text, delim);


    }
    return result;
}


// ---- END ----

// PART E: break it on purpose, after the checks pass.
//   In main, temporarily add:
//       std::string_view report{ buildReport(LOG, "ERROR") };
//       std::cout << report << '\n';
//   Predict what happens, then run it. In a comment here, write: who owned the
//   characters, when they were destroyed, and why the same thing is fine
//   with getField(LOG, 0).
//
// YOUR ANSWER:

#ifdef PROBLEM_1
void checkProblem1()
{
    std::cout << "Problem 1\n";
    const auto line1{ before(LOG, '\n') };
    const auto line2{ before(after(LOG, '\n'), '\n') };

    check(before("a,b,c", ',') == "a", "before");
    check(before("abc", ',') == "abc", "before, no delim");
    check(after("a,b,c", ',') == "b,c", "after");
    check(after("abc", ',').empty(), "after, no delim");
    check(trim("  a b  ") == "a b", "trim");
    check(trim("    ").empty(), "trim, only spaces");
    check(trim("").empty(), "trim, empty");

    check(getField(line1, 0) == "ERROR", "getField 0");
    check(getField(line1, 1) == "net", "getField 1");
    check(getField(line1, 2) == "timeout after 30s", "getField 2");
    check(getField(line1, 9).empty(), "getField, out of range");
    check(getField(line1, 1).data() == LOG.data() + LOG.find("net"), "getField did not copy");

    check(getValue(line1, "host") == "db1", "getValue host");
    check(getValue(line1, "code") == "504", "getValue code");
    check(getValue(line1, "cod").empty(), "getValue, partial key");
    check(getValue(line2, "code").empty(), "getValue, missing key");
    check(getValue(line2, "user") == "sam", "getValue user");
    check(getValue(line1, "code").data() == LOG.data() + LOG.find("504"), "getValue did not copy");

    check(buildReport(LOG, "ERROR") == "net: timeout after 30s; disk: volume /data is full", "buildReport ERROR");
    check(buildReport(LOG, "WARN") == "net: slow response", "buildReport WARN");
    check(buildReport(LOG, "DEBUG") == "", "buildReport, no matches");
}
#endif

// ============================================================================
// PROBLEM 2: SENSOR PACKET       (bits, fixed-width types, casts, promotion, assert)
// ============================================================================
//
// A wireless sensor sends each reading as one 32-bit number, because every extra
// byte costs battery. You write both ends: packing and unpacking.
//
//   bits 31-28   sensor id     0 to 15
//   bits 27-16   temperature   12-bit two's complement, in tenths of a degree
//                              (-125 means -12.5 degrees), range -2048 to 2047
//   bits 15-8    battery       0 to 255
//   bits 7-4     flags         one bit each, see below
//   bits 3-0     checksum      XOR of the other seven 4-bit groups
//
// PART A
//   Make a type alias named Packet for the right fixed-width type.
//   Make four constexpr Packet masks, one per flag:
//       flagLowBattery = bit 4, flagOverheat = bit 5,
//       flagMotion     = bit 6, flagFault    = bit 7
//
// PART B
//   computeChecksum(packet)   XOR of the seven groups in bits 31-4. Ignores
//                             whatever is currently in bits 3-0.
//   pack(id, temperature, battery, flags)
//                             id, temperature and battery are ints. flags is a
//                             Packet made by OR-ing the masks.
//                             You MUST assert that all four are in range (for
//                             flags: no bits set outside 7-4). A caller passing
//                             id 20 is a bug in the program, not bad user input,
//                             and that's what assert is for.
//                             Temperature can be negative. What do its upper 20
//                             bits look like, and where do they end up?
//
// PART C
//   getId(packet)             returns int
//   getTemperature(packet)    returns int. Must give back negative values.
//   getBattery(packet)        returns std::uint8_t
//   isValid(packet)           true if the stored checksum matches.
//
// PART D
//   hasFlag(packet, flag)     returns bool
//   setFlag(packet, flag)     These three return the updated packet, which
//   clearFlag(packet, flag)   must still pass isValid.
//   toggleFlag(packet, flag)
//
// PART E
//   isMirror(a, b)    Both are std::uint8_t. True if b is a with every bit
//                     flipped. You MUST use the ~ operator. The obvious one-liner
//                     is wrong. Try it, see which check fails, and work out why.
//
//   describe(packet)  Prints one line to std::cout, for example:
//                         id=3 temp=-12.5 battery=65
//                     There are two traps here, and both involve types.

// ---- YOUR CODE ----

using Packet = std::uint32_t;
using Group = std::uint8_t;
constexpr Packet flagLowBattery = (1u<<4);
constexpr Packet flagOverheat = (1u<<5);
constexpr Packet flagMotion = (1u<<6);
constexpr Packet flagFault = (1u<<7);

Group computeChecksum(Packet packet){
    Group result {};
    for(unsigned int i = 4; i<=28; i+=4){
        Group group {static_cast<Group>((packet & (0xFu<<i)) >> i)};
        result ^= group;
    }
    return result;

}

Packet pack(int id, int temperature, int battery, Packet flags){
    assert(id >=0 && id<=15 && "Id out of range (0-15)");
    assert(temperature >= -2048 && temperature <= 2047 && "Temperature out of range");
    assert(battery>= 0 && battery<=255 && "Battery out of range");
    Packet mask = ~(0xFu<<4);
    assert((mask & flags) == 0 && "Flags out of range");
    Packet packet{};
    packet |= (static_cast<Packet>(id)<<28) | (static_cast<Packet>(battery)<<8) | (flags);  
    temperature &= (0xFFF);
    packet |= (static_cast<Packet>(temperature)<<16);
    Group check = computeChecksum(packet);
    packet|= check;
    return packet;
}

int getId(Packet packet){
    return static_cast<int>(((packet & 0xF0000000u)>>28));
}

int getTemperature(Packet packet){
    return ((static_cast<int>(packet<<4)>>20));
}

std::uint8_t getBattery(Packet packet){
    return static_cast<std::uint8_t>(((packet & (0x0000FF00u))>>8));
}
bool isValid(Packet packet){
    Group sum = computeChecksum(packet);
    return (sum == static_cast<Group>(packet & 0x0000000Fu));
}

bool hasFlag(Packet packet, Packet flag){
    packet &= flag;
    if(packet){
        return true;
    }
    return false;
}
Packet setFlag(Packet packet, Packet flag){
    packet |= flag;
    Group checksum = computeChecksum(packet);
    packet &= (0xFFFFFFF0u);
    packet |= checksum;
    return packet;
}

Packet clearFlag(Packet packet, Packet flag){
    packet &= ~(flag);
    Group checksum = computeChecksum(packet);
    packet &= (0xFFFFFFF0u);
    packet |= checksum;
    return packet;
}

Packet toggleFlag(Packet packet, Packet flag){
    packet ^= flag;
    Group checksum = computeChecksum(packet);
    packet &= (0xFFFFFFF0u);
    packet |= checksum;
    return packet;
}

bool isMirror(Group a, Group b){
    return (a == (static_cast<Group>(~b)));
}

//   describe(packet)  Prints one line to std::cout, for example:
//                         id=3 temp=-12.5 battery=65
//                     There are two traps here, and both involve types.

//   bits 31-28   sensor id     0 to 15
//   bits 27-16   temperature   12-bit two's complement, in tenths of a degree
//                              (-125 means -12.5 degrees), range -2048 to 2047
//   bits 15-8    battery       0 to 255
//   bits 7-4     flags         one bit each, see below
//   bits 3-0     checksum      XOR of the other seven 4-bit groups

void describe(Packet packet){
    std::uint8_t id = static_cast<std::uint8_t>((packet & (0xF0000000u)) >>28);
    int temperature = ((static_cast<int>(packet)<<4)>>20);
    std::uint8_t battery = static_cast<std::uint8_t>((packet & (0x0000FF00u)) >>8);
    std::cout<<"id="<<static_cast<std::uint16_t>(id)<<" temp="<<static_cast<double>(temperature)/10<<" battery="<<static_cast<std::uint16_t>(battery)<<"\n";

}


// ---- END ----

#ifdef PROBLEM_2
void checkProblem2()
{
    std::cout << "Problem 2\n";
    static_assert(sizeof(Packet) == 4, "Packet should be 32 bits");

    const Packet p{ pack(3, -125, 65, flagMotion) };
    check(p == 0x3F834146u, "pack, whole packet");
    check(getId(p) == 3, "getId");
    check(getTemperature(p) == -125, "getTemperature, negative");
    check(getBattery(p) == 65, "getBattery");
    check(isValid(p), "isValid");
    check(!isValid(p ^ 0x00100000u), "isValid catches a flipped bit");

    const Packet edge{ pack(15, 2047, 255, 0) };
    check(getId(edge) == 15, "getId, max");
    check(getTemperature(edge) == 2047, "getTemperature, max");
    check(getBattery(edge) == 255, "getBattery, max");
    check(getTemperature(pack(0, -2048, 0, 0)) == -2048, "getTemperature, min");
    check(getTemperature(pack(0, -1, 0, 0)) == -1, "getTemperature, -1");
    check(getId(pack(0, -1, 0, 0)) == 0, "negative temperature leaves id alone");

    check(hasFlag(p, flagMotion) && !hasFlag(p, flagFault), "hasFlag");
    const Packet q{ setFlag(p, flagFault) };
    check(hasFlag(q, flagFault) && hasFlag(q, flagMotion) && isValid(q), "setFlag");
    check(setFlag(q, flagFault) == q, "setFlag twice changes nothing");
    check(clearFlag(q, flagFault) == p, "clearFlag");
    check(clearFlag(p, flagFault) == p, "clearFlag on a clear flag changes nothing");
    check(toggleFlag(toggleFlag(p, flagOverheat), flagOverheat) == p, "toggleFlag twice");

    check(isMirror(0xF0, 0x0F), "isMirror F0 0F");
    check(isMirror(0x00, 0xFF), "isMirror 00 FF");
    check(!isMirror(0xF0, 0xF0), "isMirror F0 F0");

    std::cout << "  expect: id=3 temp=-12.5 battery=65\n  got:    ";
    describe(p);
    std::cout << "  expect: id=0 temp=-0.5 battery=10\n  got:    ";
    describe(pack(0, -5, 10, 0));
}
#endif

// ============================================================================
// PROBLEM 3: COMMAND CONSOLE   (constexpr functions, unsigned wraparound, cin errors)
// ============================================================================
//
// A device takes text commands. Comparing strings again and again is slow, so
// firmware often turns each command name into a number (a hash) and compares
// numbers. The hashes of the known commands never change, so the compiler can
// work them out and the running program does no work for them. The hash of what
// the user types can only be computed at runtime. One function has to do both.
//
// PART A
//   Make a type alias named Hash for a 32-bit unsigned type.
//   hashName(name)    The FNV-1a algorithm:
//                         start with 2166136261
//                         for each character:
//                             XOR the hash with the character's byte value (0-255)
//                             multiply the hash by 16777619
//                     The multiply is supposed to wrap around. Why is that okay
//                     with this type, but not with int?
//                     char is signed on your machine. What does that do to a
//                     byte like 0xFF when it gets converted to Hash?
//                     It MUST work at compile time. The checks use static_assert,
//                     so if it can't, the file won't compile.
//
// PART B
//   In a namespace named Command, make constexpr Hash constants called
//   set, add, reset and quit, each made by calling hashName. No typed-in numbers.
//   Two names could have the same hash. Add your own static_assert that proves
//   these four are all different.
//
// PART C
//   runConsole()      Keeps a running total (starts at 0) and reads commands
//                     from std::cin until quit or the end of input:
//                         set N     total becomes N
//                         add N     adds N to the total
//                         reset     total becomes 0
//                         quit      stops
//                     N is an int, and N may be negative. After each successful
//                     set, add or reset, print "total = ...".
//                     Adding 2000000000 twice must give 4000000000.
//
//                     Bad input must never crash it, loop forever, or change the
//                     total. Print one line per bad input and carry on:
//                         unknown command       "bad command"
//                         N isn't a valid int   "bad number"
//                     "add 5xyz" is a bad number, and so is "add 99999999999".
//                     Whatever is left of a bad line must not be read as the
//                     next command.
//
//                     Useful: std::cin.fail, clear, ignore, peek, eof.
//                     (learncpp 9.5)
//
//   To test it, uncomment PROBLEM_3_CONSOLE, compile, then run:
//
//     printf 'set 10\nadd -3\nadd abc\nadd 5xyz\nadd 99999999999\nfly 5\nreset\nadd 2000000000\nadd 2000000000\nquit\n' | ./exercises
//
//   Expected:
//     total = 10
//     total = 7
//     bad number
//     bad number
//     bad number
//     bad command
//     total = 0
//     total = 2000000000
//     total = 4000000000
//
//   Then run it without "quit" at the end. It should still stop.

// ---- YOUR CODE ----


using Hash = std::uint32_t;
constexpr Hash hashName(std::string_view name){
    Hash hash {2166136261};
    constexpr Hash multiply {16777619};
    for(char c:name){
        hash ^= static_cast<Hash>((static_cast<std::uint8_t>(c)));
        hash *= multiply;
    }
    return hash;
}

// PART B
//   In a namespace named Command, make constexpr Hash constants called
//   set, add, reset and quit, each made by calling hashName. No typed-in numbers.
//   Two names could have the same hash. Add your own static_assert that proves
//   these four are all different.
//

namespace Command{
    constexpr Hash set{hashName("set")};
    constexpr Hash add{hashName("add")};
    constexpr Hash reset{hashName("reset")};
    constexpr Hash quit{hashName("quit")};
}

static_assert((Command::set != Command::add) && (Command::set != Command::reset) && (Command::set != Command::quit) && (Command::add != Command::reset) && (Command::add != Command::quit) && (Command::reset != Command::quit));
// PART C
//   runConsole()      Keeps a running total (starts at 0) and reads commands
//                     from std::cin until quit or the end of input:
//                         set N     total becomes N
//                         add N     adds N to the total
//                         reset     total becomes 0
//                         quit      stops
//                     N is an int, and N may be negative. After each successful
//                     set, add or reset, print "total = ...".
//                     Adding 2000000000 twice must give 4000000000.
//
//                     Bad input must never crash it, loop forever, or change the
//                     total. Print one line per bad input and carry on:
//                         unknown command       "bad command"
//                         N isn't a valid int   "bad number"
//                     "add 5xyz" is a bad number, and so is "add 99999999999".
//                     Whatever is left of a bad line must not be read as the
//                     next command.
//
//                     Useful: std::cin.fail, clear, ignore, peek, eof.
//                     (learncpp 9.5)
//
//   To test it, uncomment PROBLEM_3_CONSOLE, compile, then run:
//
//     printf 'set 10\nadd -3\nadd abc\nadd 5xyz\nadd 99999999999\nfly 5\nreset\nadd 2000000000\nadd 2000000000\nquit\n' | ./exercises
//
//   Expected:
//     total = 10
//     total = 7
//     bad number
//     bad number
//     bad number
//     bad command
//     total = 0
//     total = 2000000000
//     total = 4000000000
//
//   Then run it without "quit" at the end. It should still stop.

void ignoreLine(){
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

bool hasLeftover(){
    return(!(std::cin.eof()) && (std::cin.peek() != '\n'));
}
void runConsole(){
    std::int64_t total{0};
    int input{};
    std::string command{};
    while(std::cin>>command){
        Hash hash = hashName(command);
        if(hash == Command::set){
            if(!(std::cin>>input) || hasLeftover()){
                std::cin.clear();
                ignoreLine();
                std::cout<<"bad number\n";
            }
            else{
                total = input;
                std::cout<<"total = "<<total<<'\n';
            }
            
        }
        else if(hash == Command::add){
            if(!(std::cin>>input) || hasLeftover()){
                std::cin.clear();
                ignoreLine();
                std::cout<<"bad number\n";
            }
            else{
                total += input;
                std::cout<<"total = "<<total<<'\n';
            }
        }
        else if(hash == Command::reset){
            total = 0;
            std::cout<<"total = "<<total<<'\n';
        }
        else if(hash == Command::quit){
            return;
        }
        else{
            std::cout<<"bad command\n";
            ignoreLine();
        }
    }
}

// ---- END ----

#ifdef PROBLEM_3
void checkProblem3()
{
    std::cout << "Problem 3\n";
    static_assert(hashName("") == 2166136261u);
    static_assert(hashName("a") == 0xE40C292Cu);
    static_assert(hashName("foobar") == 0xBF9CF968u);
    static_assert(Command::add == hashName("add"));

    std::string typed{ "re" };
    typed += "set";
    check(hashName(typed) == Command::reset, "same function works at runtime");
    check(hashName("\xFF") == 0x7A0B824Eu, "byte above 127");
}
#endif

// ============================================================================

int main()
{
#ifdef PROBLEM_1
    checkProblem1();
#endif
#ifdef PROBLEM_2
    checkProblem2();
#endif
#ifdef PROBLEM_3
    checkProblem3();
#endif
#ifdef PROBLEM_3_CONSOLE
    runConsole();
#endif
    return 0;
}