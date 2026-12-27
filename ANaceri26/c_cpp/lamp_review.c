#include <stdio.h>

void onePair(void);
void compareOperators(void);
void manualTable(void);
void loopTable(void);
void oneFunctionCall(void);
void finalTable(void);
unsigned computeLamp(unsigned enable, unsigned request);

int main(void)
{
    onePair();
    compareOperators();
    manualTable();
    loopTable();
    oneFunctionCall();
    finalTable();
    return 0;
}

/* 1. Start with one fixed pair. "unsigned" means "unsigned int". */
void onePair(void)
{
    unsigned enable = 1, request = 0;
    unsigned lamp = enable && request;

    printf("1. One pair (enable = 1, request = 0)\n");
    printf("Logical AND, stored in lamp     %u\n", lamp);

    /* The shorter version calculates the result inside printf. */
    printf("Bitwise AND, printed directly   %u\n", enable & request);
}

/* 2. Why did both expressions give the same result for the lamp?
 * With one-bit inputs, & and && agree. With larger values they can differ.
 * && tests whether both numbers are nonzero. & compares matching bits.
 */
void compareOperators(void)
{
    unsigned a = 6, b = 3;
    printf("\n2. Logical AND versus bitwise AND\n");
    printf("6 && 3 = %d     6 & 3 = %u\n", a && b, a & b);  /* 0110 & 0011 = 0010 */

    a = 8;
    b = 4;
    printf("8 && 4 = %d     8 & 4 = %u\n", a && b, a & b);  /* 1000 & 0100 = 0000 */
    /* In C, && returns an int, so it uses %d. These unsigned & results use %u. */
}

/* 3. Write out all four input pairs by hand. Predict each result first.
 * This table gives us something to compare with the next two tables.
 * \t moves to the next tab stop. \n starts a new line.
 */
void manualTable(void)
{
    printf("\n3. All four pairs by hand\n");
    printf("Enable\tRequest\tLamp\n");
    printf("0\t0\t%u\n", 0u & 0u);
    printf("0\t1\t%u\n", 0u & 1u);
    printf("1\t0\t%u\n", 1u & 0u);
    printf("1\t1\t%u\n", 1u & 1u);
    /* The u suffix makes each number an unsigned integer. */
}

/* 4. Replace the four manual cases with two loops. No computeLamp yet. */
void loopTable(void)
{
    unsigned enable, request, lamp;
    printf("\n4. Nested loops with the calculation inside\n");
    printf("Enable\tRequest\tLamp\n");

    /* The loops assign the starting values before reading either variable. */
    for (enable = 0; enable < 2; enable++)
    {
        /* Each time enable changes, request starts over at 0. */
        for (request = 0; request < 2; request++)
        {
            /* Writing "unsigned lamp" here would hide the outer lamp. */
            lamp = enable & request;

            /* One complete row per pair. Printing enable outside this loop
             * would leave it out of every second row.
             */
            printf("%u\t%u\t%u\n", enable, request, lamp);
        }
    }
    /* Both counters now equal 2. Printing enable & request here would
     * add a stray 2 after the table because binary 10 & 10 is 10.
     */
}

/* 5. Try calling the function with fixed inputs before using it in a loop.
 * The prototype above main tells the compiler what arguments it takes
 * and what type it returns. The definition is at the bottom of this file.
 */
void oneFunctionCall(void)
{
    unsigned lamp = computeLamp(1, 0);
    printf("\n5. Fixed inputs passed to computeLamp\n");
    printf("computeLamp(1, 0) = %u\n", lamp);
    printf("computeLamp(1, 1) = %u\n", computeLamp(1, 1));
}

/* 6. Your final approach. The loops supply the test cases. The function
 * implements the gate. Print the same variables you pass to the function.
 * In the earlier i, j version, i and j changed while the printed inputs
 * stayed at 0. Using enable and request as the counters fixes that.
 */
void finalTable(void)
{
    unsigned enable, request;
    printf("\n6. Nested loops calling computeLamp\n");
    printf("Enable\tRequest\tLamp\n");

    for (enable = 0; enable < 2; enable++)
    {
        for (request = 0; request < 2; request++)
        {
            printf("%u\t", enable);
            printf("%u\t", request);
            printf("%u\n", computeLamp(enable, request));
        }
    }
}

/* One call processes exactly one pair. No printing or loops needed here. */
unsigned computeLamp(unsigned enable, unsigned request)
{
    return enable & request;
}
