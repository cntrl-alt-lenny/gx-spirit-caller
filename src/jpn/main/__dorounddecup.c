/* Adds one to the last of the first `count` digits, with carry. A carry past the first digit
 * raises the power of ten. */
#include "../game/base_ten.h"

void __dorounddecup(BaseTen *number, int count) {
    unsigned char *first = number->digitBytes;
    unsigned char *digit = first + count - 1;

    while (1) {
        if (*digit < 9) {
            (*digit)++;
            return;
        }
        if (digit == first) {
            *digit = 1;
            number->power10++;
            return;
        }
        *digit-- = 0;
    }
}
