#include <iostream>
#include <string>

int main(){
    std::string name1{};
    int age1{};
    int age2{};
    std::string name2{};

    std::cout<<"Enter name of person 1: ";
    std::getline(std::cin>>std::ws, name1);
    std::cout<<"Enter the age of "<<name1<<": ";
    std::cin>>age1;

    std::cout<<"Enter name of person 2: ";
    std::getline(std::cin>>std::ws, name2);      // Must use std::ws because cin carries a /n in the input buffer stream above
    std::cout<<"Enter the age of "<<name2<<": ";
    std::cin>>age2;

    if(age1> age2){
        std::cout<<name1<<" is older then "<<name2<<"\n";
    }
    else{
        std::cout<<name2<<" is older then "<<name1<<"\n";
    }
}