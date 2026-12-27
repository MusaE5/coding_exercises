#include <stdio.h>

unsigned computeLamp (unsigned enable, unsigned request);

int main (void) {

    unsigned enable, request;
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

    return 0;

}

unsigned computeLamp (unsigned enable, unsigned request)  {
    return enable & request;
}
