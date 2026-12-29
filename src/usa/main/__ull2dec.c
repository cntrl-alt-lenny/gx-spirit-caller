/* An integer as decimal digits 0 to 9, with the power of ten of the first one. */
#include "../game/base_ten.h"

void __ull2dec(BaseTen *out, unsigned long long value) {
    unsigned char *first;
    unsigned char *last;
    unsigned char swap;

    out->negative = 0;
    out->used = 0;
    while (value != 0) {
        unsigned char i = out->used++;
        out->digitBytes[i] = (unsigned char)(value % 10);
        value = value / 10;
    }
    /* The digits came out last first. */
    first = out->digitBytes;
    last = first + out->used - 1;
    while (first < last) {
        swap = *first;
        *first++ = *last;
        *last-- = swap;
    }
    out->power10 = out->used - 1;
}
