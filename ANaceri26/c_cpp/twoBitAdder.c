#include <stdio.h>

unsigned fullAdder(unsigned a, unsigned b, unsigned cin);
unsigned twoBitAdder(unsigned a, unsigned b, unsigned cin);

int main (void) {

    printf("%u", twoBitAdder(3, 2, 1));

}

unsigned fullAdder(unsigned a, unsigned b, unsigned cin)    {

    unsigned halfsum = a ^ b;
    unsigned halfcarry = a & b;
    unsigned sum = halfsum ^ cin;
    unsigned secondcarry = halfsum & cin;
    unsigned carry = secondcarry | halfcarry;

    return ( carry << 1 ) | sum;

}

unsigned twoBitAdder(unsigned a, unsigned b, unsigned cin)  {

    unsigned FA0 = fullAdder(a & 1, b & 1, cin);
    unsigned sum0 = FA0 & 1;
    unsigned carry1 = (FA0 >> 1) & 1;
    unsigned FA1 = fullAdder((a >> 1) & 1, (b >> 1) & 1, carry1);
    unsigned sum1 = FA1 & 1;
    unsigned carryout = (FA1 >> 1) & 1;

    return ((carryout << 2) | sum1 << 1) | sum0;
}
