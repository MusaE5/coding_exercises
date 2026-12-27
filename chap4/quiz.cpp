#include<iostream>
#include<cstdint>
#define QUESTION_3

int main(){
    #ifdef QUESTION_2
    double num1{};
    double num2{};
    char symbol{};      

    std::cout<<"Enter a double value\n";
    std::cin>>num1;
    std::cout<<"Enter another value\n";
    std::cin>>num2;
    std::cout<<"Enter an operation : + - * /: ";
    std::cin>>symbol;

    
    if (symbol == '+')
    std::cout << num1 << " " << symbol << " " << num2 << " is " << num1 + num2;
    else if (symbol == '-')
        std::cout << num1 << " " << symbol << " " << num2 << " is " << num1 - num2;
    else if (symbol == '*')
        std::cout << num1 << " " << symbol << " " << num2 << " is " << num1 * num2;
    else if (symbol == '/')
        std::cout << num1 << " " << symbol << " " << num2 << " is " << num1 / num2;

    #endif

    #ifdef QUESTION_3

    const double gravity{9.8};
    double meters{};
    double distance{};
    

    std::cout<<"Enter the height of the tower in meters: ";
    std::cin>>meters;

    for(int i = 0; i<=5; ++i){
        distance = gravity * ((i*i)/2.0); // dividing by 2.0 will do implicit conversion to double
        double newHeight = meters-distance;
        if(newHeight<0){
            newHeight = 0;
        }
        std::cout<<"At "<<i<<" seconds, the ball is at: ";
        std::cout<<newHeight<<'\n';


    }
    #endif

    return 0;
    
}