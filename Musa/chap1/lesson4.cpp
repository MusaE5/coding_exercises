#include <iostream>


int main(){
    int x {5};
    std::cout<<x<<std::endl;


    //Compiler error int y {7.9};
   
    int z = 7.9;
    std::cout<<z<<std::endl; // this will print 7. Truncates/


    int a {};
    std::cout<<a<<std::endl; // print 0
    
    int c, q = 6;
    std::cout<<c<<std::endl;
    std::cout<<q<<std::endl;





}

