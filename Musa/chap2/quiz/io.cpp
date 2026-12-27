#include<iostream>

int readNumber(){
    std::cout<<"Enter number:"<<"\n";
    int x{};
    std::cin>>x;
    return x;
}

void writeAnswer(int x){
    std::cout<<"The number is: "<<x<<'\n';
}