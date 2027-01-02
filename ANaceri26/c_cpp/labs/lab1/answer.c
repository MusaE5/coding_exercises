#include <stdint.h>
#include <stddef.h>

int reading(uint8_t status) {
    if ((status >> 7 & 1u) == 1u) {
        return (status & 0x07);
    }
    else    {
        return -1; 
    }
}

size_t count_valid(const uint8_t statuses[], size_t length) {
    size_t count = 0;

    for (size_t i = 0; i < length; i++) {
        if (reading(statuses[i]) != -1) {
            count++;
        }
    }

    return count;
}
