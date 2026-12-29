/* Every caller also passes the buffer capacity; it is not used here. */
#include "../game/cps_numbers.h"

void CPSi_char_from_big(unsigned char *dst, unsigned short *src, int n, int capacity) {
    dst += n - 1;
    for (; n > 1; n -= 2) {
        *dst-- = *src;
        *dst-- = *src++ >> 8;
    }
    if (n > 0) {
        *dst = *src;
    }
}
