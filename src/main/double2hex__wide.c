/* double2hex for the wide printf: the same text in wide characters, written backwards from `end`.
 * Returns the first character, or 0 for a precision over PRINTF_CONVERSION_MAX. */
#include "game/base_ten.h"

extern void __num2dec(const DigitRequest *request, double value, BaseTen *out);
extern double Runtime_AbsoluteDouble(double value);
extern unsigned short *wcscpy(unsigned short *dst, const unsigned short *src);
extern unsigned short *long2str__wide(unsigned int value, unsigned short *end,
                                      WidePrintfFormat fmt);
extern unsigned short gWideHexFloatZeroText[], gWideUpperNegativeInfText[],
    gWideNegativeInfinityLower[], gWideInfString[], gWideInfinityText[];
extern unsigned short gWideNegativeNanUpperText[], gWideNegativeNanLowerText[]; /* L"-NAN", L"-nan" */
extern unsigned short gWideNanText[], gWideNanLowerText[];

unsigned short *double2hex__wide(double value, unsigned short *end, WidePrintfFormat format) {
    DigitRequest request;
    WidePrintfFormat exponentFormat;
    BaseTen decimal;
    unsigned short *out = end;
    double number = value;
    int i;
    signed char *bytes;
    unsigned int exponent;
    unsigned char *mantissa;
    int remaining, bit;
    unsigned char digit;

    if (format.precision > PRINTF_CONVERSION_MAX) {
        return 0;
    }
    request.unk00 = 0;
    request.requestedDigits = BASE_TEN_DIGITS;
    __num2dec(&request, number, &decimal);
    if (0.0 == Runtime_AbsoluteDouble(value)) {
        out = end - 6;
        wcscpy(out, gWideHexFloatZeroText);
        return out;
    }
    if (decimal.digitBytes[0] == 'I') {
        if (decimal.negative) {
            out = end - 5;
            if (format.conversion == 'A') {
                wcscpy(out, gWideUpperNegativeInfText);
            } else {
                wcscpy(out, gWideNegativeInfinityLower);
            }
        } else {
            out = end - 4;
            if (format.conversion == 'A') {
                wcscpy(out, gWideInfString);
            } else {
                wcscpy(out, gWideInfinityText);
            }
        }
        return out;
    }
    if (decimal.digitBytes[0] == 'N') {
        if (decimal.negative) {
            out = end - 5;
            if (format.conversion == 'A') {
                wcscpy(out, gWideNegativeNanUpperText);
            } else {
                wcscpy(out, gWideNegativeNanLowerText);
            }
        } else {
            out = end - 4;
            if (format.conversion == 'A') {
                wcscpy(out, gWideNanText);
            } else {
                wcscpy(out, gWideNanLowerText);
            }
        }
        return out;
    }
    /* How long2str__wide is to write the exponent: signed decimal, at least one digit. */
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
        signed char swap = bytes[i];

        bytes[i] = bytes[7 - i];
        bytes[7 - i] = swap;
    }
    exponent = ((unsigned char *)&value)[0];
    exponent <<= 25;
    exponent |= (unsigned int)((unsigned char *)&value)[1] << 17;
    exponent = (exponent >> 21) & 0x7ff;
    out = long2str__wide((int)exponent - 1023, end, exponentFormat);
    if (format.conversion == 'a') {
        *--out = 'p';
    } else {
        *--out = 'P';
    }
    /* `bit` is the lowest bit of the next digit, counted from the sign; bits 0 to 11 are the
     * sign and exponent. */
    bit = format.precision * 4 + 11;
    mantissa = (unsigned char *)&value;
    for (remaining = format.precision; remaining >= 1; remaining--, bit -= 4) {
        if (bit < 64) {
            int shift = 7 - (bit & 7);

            digit = mantissa[bit >> 3] >> shift;
            if ((bit & ~7) != ((bit - 4) & ~7)) {
                digit |= mantissa[(bit >> 3) - 1] << 8 >> shift;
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
        *--out = digit;
    }
    if (format.precision != 0 || format.alternate != 0) {
        *--out = '.';
    }
    *--out = '1';
    if (format.conversion == 'a') {
        *--out = 'x';
    } else {
        *--out = 'X';
    }
    *--out = '0';
    if (decimal.negative) {
        *--out = '-';
    } else if (format.sign == PRINTF_SIGN_PLUS) {
        *--out = '+';
    } else if (format.sign == PRINTF_SIGN_SPACE) {
        *--out = ' ';
    }
    return out;
}
