/* Which way to round when only the first `count` digits are kept: 1 up, -1 down. An exact half
 * goes to the even digit. */
#include "../game/base_ten.h"

int __must_round(const BaseTen *number, int count) {
    unsigned char dropped = number->digitBytes[count];
    const unsigned char *digit = &number->digitBytes[count];
    const unsigned char *end;

    if (dropped > 5) {
        return 1;
    }
    if (dropped < 5) {
        return -1;
    }
    end = number->digitBytes + number->used;
    for (++digit; digit < end; ++digit) {
        if (*digit != 0) {
            return 1;
        }
    }
    return (number->digitBytes[count - 1] & 1) ? 1 : -1;
}
