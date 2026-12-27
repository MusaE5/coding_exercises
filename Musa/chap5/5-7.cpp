#include <iostream>
#include <string>

int main(){
    std::string name{};
    int age;
    int counter = 0;

    std::cout<<"Enter your name: ";
    std::getline(std::cin>>std::ws, name);
    std::cout<<"Enter your age: ";
    std::cin>>age;

    for(char c: name){
        if((c >= 'a' && c<= 'z') || (c>= 'A' && c<= 'Z')){
            counter++;
        }
    }
    
    std::cout<<"Your age + length of name is: "<<counter+age;

    return 0;



}