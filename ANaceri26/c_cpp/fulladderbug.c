#include <stdio.h>

unsigned fullAdder(unsigned a, unsigned b, unsigned cin);

int main (void) {

    unsigned i, j, k;
    printf("A\tB\tCin\tActual\tExpected\tStatus\n");
    for ( i = 0; i < 2; i++)
    {
        for ( j = 0; j < 2; j++)
        {
            for ( k = 0; k < 2; k++)
            {
                unsigned actual = fullAdder(i, j, k);
                unsigned expected = i + j + k;
                printf("%u\t", i);
                printf("%u\t", j);
                printf("%u\t", k);
                printf("%u\t", actual);
                printf("%u\t", expected);

                if (actual == expected)
                {
                    printf("PASS\n");
                }
                else    {
                    printf("FAIL\n");
                }

            }

        }

    }

}

unsigned fullAdder(unsigned a, unsigned b, unsigned cin)    {

    unsigned halfsum = a ^ b;
    unsigned halfcarry = a & b;
    unsigned sum = halfsum ^ cin;
    unsigned secondcarry = halfsum | cin;
    unsigned carry = secondcarry | halfcarry;

    return ( carry << 1 ) | sum;

}
