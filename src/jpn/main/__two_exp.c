/* 2 to the power `exponent` in decimal, to at most 32 digits: from a table of digit strings, or
 * else as the square of the half power, times 2 or 1/2 when `exponent` is odd. */
#include "game/base_ten.h"

extern void __str2dec(BaseTen *out, const char *text, int power10);
extern void __timesdec(BaseTen *product, const BaseTen *left, const BaseTen *right);
extern char gTwoPowMinus64Digits[], gTwoExpMinus53Digits[], gTwoExpMinus32Digits[],
    gTwoExpMinus16Digits[], gTwoExpMinus8Digits[], gTwoExpDigitsNeg7[], gTwoExpDigitsNeg6[],
    gTwoExpMinus5Digits[], gTwoExpMinus4Digits[], gTwoExpMinus3Digits[], gTwoPowMinus2Digits[],
    gTwoExpMinus1Digits[], gTwoExpZeroDigits[], gTwoExp1Digits[], gTwoPow2Digits[],
    gTwoExp3Digits[], gTwoExpDigits4[], gTwoExp5Digits[], gTwoExpDigits6[], gTwoExp7Digits[],
    gTwoPow8Digits[];

void __two_exp(BaseTen *out, int exponent) {
    BaseTen half, square;

    switch (exponent) {
    case -64:
        __str2dec(out, gTwoPowMinus64Digits, -20);
        return;
    case -53:
        __str2dec(out, gTwoExpMinus53Digits, -16);
        return;
    case -32:
        __str2dec(out, gTwoExpMinus32Digits, -10);
        return;
    case -16:
        __str2dec(out, gTwoExpMinus16Digits, -5);
        return;
    case -8:
        __str2dec(out, gTwoExpMinus8Digits, -3);
        return;
    case -7:
        __str2dec(out, gTwoExpDigitsNeg7, -3);
        return;
    case -6:
        __str2dec(out, gTwoExpDigitsNeg6, -2);
        return;
    case -5:
        __str2dec(out, gTwoExpMinus5Digits, -2);
        return;
    case -4:
        __str2dec(out, gTwoExpMinus4Digits, -2);
        return;
    case -3:
        __str2dec(out, gTwoExpMinus3Digits, -1);
        return;
    case -2:
        __str2dec(out, gTwoPowMinus2Digits, -1);
        return;
    case -1:
        __str2dec(out, gTwoExpMinus1Digits, -1);
        return;
    case 0:
        __str2dec(out, gTwoExpZeroDigits, 0);
        return;
    case 1:
        __str2dec(out, gTwoExp1Digits, 0);
        return;
    case 2:
        __str2dec(out, gTwoPow2Digits, 0);
        return;
    case 3:
        __str2dec(out, gTwoExp3Digits, 0);
        return;
    case 4:
        __str2dec(out, gTwoExpDigits4, 1);
        return;
    case 5:
        __str2dec(out, gTwoExp5Digits, 1);
        return;
    case 6:
        __str2dec(out, gTwoExpDigits6, 1);
        return;
    case 7:
        __str2dec(out, gTwoExp7Digits, 2);
        return;
    case 8:
        __str2dec(out, gTwoPow8Digits, 2);
        return;
    }
    /* exponent / 2; written out because the original masks the sign bit first. */
    __two_exp(&half, (exponent + (int)(((unsigned int)exponent & 0x80000000) >> 31)) >> 1);
    __timesdec(out, &half, &half);
    if (!(exponent & 1)) {
        return;
    }
    square = *out;
    if (exponent > 0) {
        __str2dec(&half, gTwoExp1Digits, 0);
    } else {
        __str2dec(&half, gTwoExpMinus1Digits, -1);
    }
    __timesdec(out, &square, &half);
}
