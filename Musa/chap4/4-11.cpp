#include <iostream>
#include <cstdint>

int main(){
char c {};


std::cout<<"Enter a single character: ";
std::cin>>c;
std::cout<<"You entered '"<<c<<"', which has ASCII code "<<c+0<<'\n';


int8_t copy{5};
char d{copy};
std::cout<<d<<'\n';

return 0;

}
