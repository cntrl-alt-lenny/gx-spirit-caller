/* product = left * right, by long multiplication, one column of the result at a time. What does
 * not fit in 32 digits is rounded off; an exact half goes to the even digit. The signs are not
 * looked at: the product is always marked not negative. */
#include "game/base_ten.h"

extern void __dorounddecup(BaseTen *number, int count);

void __timesdec(BaseTen *product, const BaseTen *left, const BaseTen *right) {
    unsigned char work[2 * BASE_TEN_DIGITS];
    unsigned int carry = 0;
    int column;
    unsigned char *out;
    unsigned char *end;
    int terms;
    int leftIndex;
    int rightIndex;
    const unsigned char *leftDigit;
    const unsigned char *rightDigit;
    const unsigned char *rest;
    int kept;

    column = left->used + right->used - 1;
    out = work + column + 1;
    end = out;
    product->negative = 0;
    while (column > 0) {
        rightIndex = right->used - 1;
        leftIndex = column - rightIndex - 1;
        if (leftIndex < 0) {
            leftIndex = 0;
            rightIndex = column - 1;
        }
        leftDigit = left->digitBytes + leftIndex;
        rightDigit = right->digitBytes + rightIndex;
        terms = rightIndex + 1;
        if (terms > left->used - leftIndex) {
            terms = left->used - leftIndex;
        }
        for (; terms > 0; terms--, leftDigit++, rightDigit--) {
            carry += *leftDigit * *rightDigit;
        }
        *--out = carry % 10;
        carry /= 10;
        column--;
    }
    product->power10 = left->power10 + right->power10;
    if (carry != 0) {
        *--out = carry;
        product->power10++;
    }
    for (kept = 0; kept < BASE_TEN_DIGITS && out < end; kept++, out++) {
        product->digitBytes[kept] = *out;
    }
    product->used = kept;
    if (out >= end || *out < 5) {
        return;
    }
    if (*out == 5) {
        for (rest = out + 1; rest < end; rest++) {
            if (*rest != 0) {
                goto roundUp;
            }
        }
        if ((out[-1] & 1) == 0) {
            return;
        }
    }
roundUp:
    __dorounddecup(product, product->used);
}
