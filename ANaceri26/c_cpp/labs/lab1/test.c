#include <stdint.h>
#include <stdio.h>
int reading(uint8_t);
size_t count_valid(const uint8_t statuses[], size_t length);
int main(void) {
    for(int i=0;i<256;i++){
        int want = (i<128) ? -1 : i%8;
        int got = reading((uint8_t)i);
        if (got!=want) {
            printf("byte 0x%02X expected %d got %d\n",(unsigned)i,want,got);
            return 1;
        }
    }
    puts("PASS 256 status bytes");

    const uint8_t statuses[] = {0x85, 0x7F, 0x80, 0x03};
    size_t want = 2;
    size_t got = count_valid(statuses, sizeof(statuses) / sizeof(statuses[0]));

    if (got != want) {
        printf("count_valid expected %zu got %zu\n", want, got);
        return 1;
    }
    puts("PASS count_valid");

}
