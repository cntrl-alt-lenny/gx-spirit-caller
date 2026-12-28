/* The %a and %A conversions, written backwards from `end`. A finite number other than zero is
 * "0x1.<hex digits>p<exponent>", without the point for precision 0 unless '#' is given; zero,
 * infinity and NaN are fixed texts. Returns the first character, or 0 for a precision over
 * PRINTF_CONVERSION_MAX. */
#include <runtime/intrinsics.h>

#include "game/base_ten.h"

extern char gHexFloatZeroText[];
extern char gNegativeInfinityUpper[], gMinusInfLowerText[], gUpperNegativeNanText[],
    gMinusNanLowerText[], gInfText[], gInfinityText[], gNanUpperString[], gNanStringLower[];
extern void __num2dec(const DigitRequest *request, double value, BaseTen *out);
extern double Runtime_AbsoluteDouble(double value);
extern char *long2str(unsigned int value, char *end, PrintfFormat format);

char *double2hex(double value, char *end, PrintfFormat format) {
    DigitRequest request;
    PrintfFormat exponentFormat;
    BaseTen decimal;
    int i;
    signed char *bytes;
    unsigned char *mantissa;
    int remaining;
    int bit;
    unsigned char digit;
    signed char swap;
    unsigned int exponent;
    char *p;
    double number = value;

    if (format.precision > PRINTF_CONVERSION_MAX) {
        return 0;
    }
    request.unk00 = 0;
    request.requestedDigits = BASE_TEN_DIGITS;
    __num2dec(&request, number, &decimal);
    if (0.0 == Runtime_AbsoluteDouble(value)) {
        p = end - 6;
        __memcpy(p, gHexFloatZeroText, 6);
        return p;
    }
    if (decimal.digitBytes[0] == 'I') {
        if (decimal.negative) {
            p = end - 5;
            if (format.conversion == 'A') {
                __memcpy(p, gNegativeInfinityUpper, 5);
                return p;
            } else {
                __memcpy(p, gMinusInfLowerText, 5);
                return p;
            }
        } else {
            p = end - 4;
            if (format.conversion == 'A') {
                __memcpy(p, gInfText, 4);
                return p;
            } else {
                __memcpy(p, gInfinityText, 4);
                return p;
            }
        }
    }
    if (decimal.digitBytes[0] == 'N') {
        if (decimal.negative) {
            p = end - 5;
            if (format.conversion == 'A') {
                __memcpy(p, gUpperNegativeNanText, 5);
                return p;
            } else {
                __memcpy(p, gMinusNanLowerText, 5);
                return p;
            }
        } else {
            p = end - 4;
            if (format.conversion == 'A') {
                __memcpy(p, gNanUpperString, 4);
                return p;
            } else {
                __memcpy(p, gNanStringLower, 4);
                return p;
            }
        }
    }
    /* How long2str is to write the exponent: signed decimal, at least one digit. */
    exponentFormat.justify = 1;
    exponentFormat.sign = PRINTF_SIGN_PLUS;
    exponentFormat.hasPrecision = 0;
    exponentFormat.alternate = 0;
    exponentFormat.length = 0;
    exponentFormat.width = 0;
    exponentFormat.precision = 1;
    exponentFormat.conversion = 'd';
    /* Turn the double round, so that its most significant byte comes first. */
    bytes = (signed char *)&value;
    for (i = 0; i < 4; i++) {
        swap = bytes[i];
        bytes[i] = bytes[7 - i];
        bytes[7 - i] = swap;
    }
    exponent = (unsigned int)((unsigned char *)&value)[0] << 25;
    exponent |= (unsigned int)((unsigned char *)&value)[1] << 17;
    exponent = (exponent >> 21) & 0x7ff;
    p = long2str(exponent - 0x3ff, end, exponentFormat);
    if (format.conversion == 'a') {
        *--p = 'p';
    } else {
        *--p = 'P';
    }
    /* `bit` is the lowest bit of the next digit, counted from the sign; bits 0 to 11 are the
     * sign and exponent. */
    mantissa = (unsigned char *)&value;
    bit = format.precision * 4 + 11;
    for (remaining = format.precision; remaining >= 1; remaining--, bit -= 4) {
        if (bit < 64) {
            digit = mantissa[bit >> 3] >> (7 - (bit & 7));
            if ((bit & ~7) != ((bit - 4) & ~7)) {
                digit |= (mantissa[(bit >> 3) - 1] << 8) >> (7 - (bit & 7));
            }
            digit &= 15;
            if (digit < 10) {
                digit += '0';
            } else if (format.conversion == 'a') {
                digit += 'a' - 10;
            } else {
                digit += 'A' - 10;
            }
        } else {
            digit = '0';
        }
        *--p = digit;
    }
    if (format.precision != 0 || format.alternate != 0) {
        *--p = '.';
    }
    *--p = '1';
    if (format.conversion == 'a') {
        *--p = 'x';
    } else {
        *--p = 'X';
    }
    *--p = '0';
    if (decimal.negative) {
        *--p = '-';
    } else if (format.sign == PRINTF_SIGN_PLUS) {
        *--p = '+';
    } else if (format.sign == PRINTF_SIGN_SPACE) {
        *--p = ' ';
    }
    return p;
}
