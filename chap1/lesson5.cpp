#include <iostream>  // for std::cout and std::cin

// (a) letter input — not a valid digit at all, extraction fails immediately
// expect: x becomes 0 (cin's failure rule), not leftover garbage

// (b) fractional input — extraction stops at '.', which isn't valid for int
// expect: only the integer part before '.' gets extracted, no rounding

// (c) small negative int — '-' is a valid leading character for a signed int
// expect: extracts normally, no failure

// (d) word input — same as (a), first character isn't a digit
// expect: x becomes 0

// (e) number bigger than int can hold — valid digits, but out of range
// expect: ??? check whether this behaves like (a)/(d) failure, or something else

// (f) "123abc" — extraction takes leading digits, stops at first letter
// expect: x = 123, "abc" left unconsumed in the buffer

// (g) "abc123" — first character isn't a digit at all
// expect: same failure mode as (a)/(d), x becomes 0, "abc123" untouched in buffer?

// (h) "   +5" — leading whitespace discarded first, then '+' — is a leading sign valid?
// expect: check whether '+' is treated like '-' (valid sign) or rejected

// (i) "5b6" — extraction takes leading digit(s), stops at first invalid char
// expect: x = 5, "b6" left in buffer

int main()
{
    std::cout << "Enter a number: "; // ask user for a number
    int x{1}; // define variable x to hold user input
    std::cin >> x; // get number from keyboard and store it in variable x
    std::cout << "You entered " << x << '\n';

    return 0;
}