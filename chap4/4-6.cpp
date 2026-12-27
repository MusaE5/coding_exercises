#include <iostream>
#include <cstddef>
#include <cstdint>
#include <limits>

int main()
{
    std::int8_t y {100};   // initialize 8-bit integral type with value 65
    std::cout << y << '\n'; // You're probably expecting this to print 65

    std::cout << "least 8:  " << sizeof(std::int_least8_t)  * 8 << " bits\n";
	std::cout << "least 16: " << sizeof(std::int_least16_t) * 8 << " bits\n";
	std::cout << "least 32: " << sizeof(std::int_least32_t) * 8 << " bits\n";
	std::cout << '\n';
	std::cout << "fast 8:  "  << sizeof(std::int_fast8_t)   * 8 << " bits\n";
	std::cout << "fast 16: "  << sizeof(std::int_fast16_t)  * 8 << " bits\n";
	std::cout << "fast 32: "  << sizeof(std::int_fast32_t)  * 8 << " bits\n";

    
    std::size_t s {sizeof(char[3000000000])} ;
    std::cout << s << '\n';

    std::cout << std::numeric_limits<std::size_t>::max() << '\n';

    return 0;
}