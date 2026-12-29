/* Rounds a number of digit characters to its first `n` digits and drops the zeros at the end; an
 * exact half goes to the even digit. */
#include "../game/base_ten.h"

void round_decimal(BaseTen *d, int n) {
    signed char *p;
    signed char *end;
    signed char digit;
    int carry;

    if (n < 0) {
    resetToZero:
        d->power10 = 0;
        d->used = 1;
        d->digitBytes[0] = '0';
        return;
    }
    if (n >= d->used) {
        return;
    }
    end = (signed char *)d->digitBytes;
    p = end + n + 1;
    digit = *--p - '0';
    if (digit == 5) {
        end += d->used;
        do {
            --end;
            if (end <= p) {
                break;
            }
        } while (*end == '0');
        if (end == p) {
            carry = p[-1] & 1;
        } else {
            carry = 1;
        }
    } else {
        carry = digit > 5;
    }
    while (n != 0) {
        digit = *--p - '0' + carry;
        carry = digit > 9;
        if (carry || digit == 0) {
            --n;
        } else {
            *p = digit + '0';
            break;
        }
    }
    if (carry) {
        ++d->power10;
        d->used = 1;
        d->digitBytes[0] = '1';
    } else if (n == 0) {
        goto resetToZero;
    } else {
        d->used = n;
    }
}
