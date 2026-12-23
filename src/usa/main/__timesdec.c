#include "game/types.h"

enum { MAX_DIGITS = 32 };

/* A decimal number: digits[0] is the most significant of `count` digits. */
typedef struct Decimal {
    /* 0x00 */ u8 sign;
    /* 0x01 */ u8 pad1;
    /* 0x02 */ short exponent;
    /* 0x04 */ u8 count;
    /* 0x05 */ u8 digits[MAX_DIGITS];
} Decimal;

/* Adds one to the last of the first `count` digits, with carry. */
extern void __dorounddecup(Decimal *number, int count);

/* product = left * right, by long multiplication, one column of the result at a time.
 * What does not fit in 32 digits is rounded off; an exact half goes to the even digit. */
void __timesdec(Decimal *product, const Decimal *left, const Decimal *right) {
    u8 work[2 * MAX_DIGITS];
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

    column = left->count + right->count - 1;
    out = work + column + 1;
    end = out;
    product->sign = 0;
    while (column > 0) {
        rightIndex = right->count - 1;
        leftIndex = column - rightIndex - 1;
        if (leftIndex < 0) {
            leftIndex = 0;
            rightIndex = column - 1;
        }
        leftDigit = left->digits + leftIndex;
        rightDigit = right->digits + rightIndex;
        terms = rightIndex + 1;
        if (terms > left->count - leftIndex) {
            terms = left->count - leftIndex;
        }
        for (; terms > 0; terms--, leftDigit++, rightDigit--) {
            carry += *leftDigit * *rightDigit;
        }
        *--out = carry % 10;
        carry /= 10;
        column--;
    }
    product->exponent = left->exponent + right->exponent;
    if (carry != 0) {
        *--out = carry;
        product->exponent++;
    }
    for (kept = 0; kept < MAX_DIGITS && out < end; kept++, out++) {
        product->digits[kept] = *out;
    }
    product->count = kept;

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
    __dorounddecup(product, product->count);
}
