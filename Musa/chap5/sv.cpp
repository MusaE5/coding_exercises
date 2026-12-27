#include<iostream>
#include<string>
#include<string_view>

int main(){
    std::string s{"Hello saevesvWorld"};
    std::string_view sv{s};

    s = "Looooooooooooooooooooooooooooooooooooooooooooooooooooooooong string";
    std::cout<<sv<<'\n';

    sv = s;

    std::cout<<sv<<'\n';
}