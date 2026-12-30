#include<cstdint>
template<std::uint64_t N>
constexpr std::uint64_t factorial(){
    std::uint64_t result = 1;
    for(std::size_t i=2; i<=N; ++i){
        result *= i;
    }
    return result;
}


//Write a constexpr function template with a non-type template parameter that returns the factorial of the template argument. 
// The following program should fail to compile when it reaches factorial<-3>()

// define your factorial() function template here

int main()
{
    static_assert(factorial<0>() == 1);
    static_assert(factorial<3>() == 6);
    static_assert(factorial<5>() == 120);

    factorial<-3>(); // should fail to compile

    return 0;
}