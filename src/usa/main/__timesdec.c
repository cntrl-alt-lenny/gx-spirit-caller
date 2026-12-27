#include "game/types.h"

enum {
    DIGIT_LIMIT = 32
}; /* The first of the used digits carries the highest power of ten. */
typedef struct BaseTen {
    /* 0x00 */
    u8 negative; /* 0x01 */
    u8 unk01; /* 0x02 */
    short power10; /* 0x04 */
    u8 used; /* 0x05 */
    u8 digitBytes[DIGIT_LIMIT];
} BaseTen; /* Adds one to the last of the first `count` digits, with carry. */
extern void __dorounddecup(BaseTen *number, int count);
/* product = left * right, by long multiplication, one column of the result at a time.
 * What does not fit in 32 digits is rounded off; an exact half goes to the even digit. */
void __timesdec(BaseTen *product, const BaseTen *left, const BaseTen *right) {
    u8 work[2 * DIGIT_LIMIT];
    u32 carry = 0;
    int column;
    u8 *out;
    u8 *end;
    int terms;
    int leftIndex;
    int rightIndex;
    const u8 *leftDigit;
    const u8 *rightDigit;
    const u8 *rest;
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
    for (kept = 0; kept < DIGIT_LIMIT && out < end; kept++, out++) {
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
