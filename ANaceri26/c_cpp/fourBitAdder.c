#include <stdio.h>

int main(void) {
    unsigned a = 15;
    unsigned b = 1;
    unsigned cin = 0;

    unsigned fullResult = a + b + cin;

    unsigned sum = fullResult & 0x0F;

    unsigned cout = (fullResult >> 4) & 0x01;

    printf("Full result: %u\n", fullResult);
    printf("Sum: %u\n", sum);
    printf("Carry: %u\n", cout);

    unsigned signA = (a >> 3) & 0x01;
    unsigned signB = (b >> 3) & 0x01;
    unsigned signSum = (sum >> 3) & 0x01;
    unsigned overflow1 = (signA == signB) && (signSum != signA);

    unsigned carry3 = ((a & 0x07) + (b & 0x07) + cin) >> 3;
    unsigned overflow2 = carry3 ^ cout;

    printf("Overflow (sign): %u\n", overflow1);
    printf("Overflow (carry XOR): %u\n", overflow2);

    return 0;
}