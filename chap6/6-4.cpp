#include <iostream>
#define PART_2

#ifdef PART_1
int add(int x, int y)
{
    return x + y;
}

int main()
{
    int x { 5 };
    int value{ add(x, ++x) }; // undefined behavior: is this 5 + 6, or 6 + 6?
    // It depends on what order your compiler evaluates the function arguments in

    std::cout << value << '\n'; // value could be 11 or 12, depending on how the above line evaluates!

    return 0;
}
#endif
#ifdef PART_2

int main(){
    const char* name = "h";
    const std::string name1 = "Hi";
    std::cout<<(true ? name: name1);
}
#endif