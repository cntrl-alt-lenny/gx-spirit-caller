#include "../game/format_text.h"
#include "../game/character_tables.h"

/* Formats a double as decimal text backwards from the end of a buffer (%e, %f and %g
 * conversions); returns the first character, or 0 when the precision or a tested length is over
 * PRINTF_CONVERSION_MAX. */
#include <runtime/intrinsics.h>

#include "../game/base_ten.h"

#define CHAR_CLASS_UPPER 0x200

extern char gNegativeInfinityUpper[], gMinusInfLowerText[], gUpperNegativeNanText[],
    gMinusNanLowerText[], gInfText[], gInfinityText[], gNanUpperString[], gNanStringLower[];

static inline int isUpper(int c) {
    return c < 0 || c >= 128 ? 0 : gCharClasses[c] & CHAR_CLASS_UPPER;
}

char *float2str(double value, char *end, PrintfFormat format) {
    BaseTen decimal;
    DigitRequest request;
    char *digits;
    char *cursor;
    int exponent, remaining, count, exponentSign;
    int integerDigits, fractionDigits;

    if (format.precision > PRINTF_CONVERSION_MAX) {
        return 0;
    }
    request.unk00 = 0;
    request.requestedDigits = BASE_TEN_DIGITS;
    __num2dec(&request, value, &decimal);
    digits = (char *)decimal.digitBytes + decimal.used;
    while (decimal.used > 1 && *--digits == '0') {
        --decimal.used;
        ++decimal.power10;
    }
    switch (*decimal.digitBytes) {
    case '0':
        decimal.power10 = 0;
        break;
    case 'I':
        if (value < 0) {
            cursor = end - 5;
            if (isUpper(format.conversion)) {
                __memcpy(cursor, gNegativeInfinityUpper, 5);
            } else {
                __memcpy(cursor, gMinusInfLowerText, 5);
            }
        } else {
            cursor = end - 4;
            if (isUpper(format.conversion)) {
                __memcpy(cursor, gInfText, 4);
            } else {
                __memcpy(cursor, gInfinityText, 4);
            }
        }
        return cursor;
    case 'N':
        if (decimal.negative) {
            cursor = end - 5;
            if (isUpper(format.conversion)) {
                __memcpy(cursor, gUpperNegativeNanText, 5);
            } else {
                __memcpy(cursor, gMinusNanLowerText, 5);
            }
        } else {
            cursor = end - 4;
            if (isUpper(format.conversion)) {
                __memcpy(cursor, gNanUpperString, 4);
            } else {
                __memcpy(cursor, gNanStringLower, 4);
            }
        }
        return cursor;
    }
    /* From the power of the last digit to the power of the first. */
    decimal.power10 += decimal.used - 1;
    cursor = end;
    *--cursor = 0;
    switch (format.conversion) {
    case 'g':
    case 'G':
        if (decimal.used > format.precision) {
            round_decimal(&decimal, format.precision);
        }
        if (decimal.power10 < -4 || decimal.power10 >= format.precision) {
            if (format.alternate) {
                --format.precision;
            } else {
                format.precision = decimal.used - 1;
            }
            if (format.conversion == 'g') {
                format.conversion = 'e';
            } else {
                format.conversion = 'E';
            }
            goto scientific;
        }
        if (format.alternate) {
            format.precision -= decimal.power10 + 1;
        } else if ((format.precision = decimal.used - (decimal.power10 + 1)) < 0) {
            format.precision = 0;
        }
        goto fixedPoint;
    case 'e':
    case 'E':
    scientific:
        if (decimal.used > format.precision + 1) {
            round_decimal(&decimal, format.precision + 1);
        }
        exponent = decimal.power10;
        exponentSign = '+';
        if (exponent < 0) {
            exponent = -exponent;
            exponentSign = '-';
        }
        for (count = 0; exponent || count < 2; ++count) {
            *--cursor = exponent % 10 + '0';
            exponent /= 10;
        }
        *--cursor = exponentSign;
        *--cursor = format.conversion;
        if (end - cursor + format.precision > PRINTF_CONVERSION_MAX) {
            return 0;
        }
        if (decimal.used < format.precision + 1) {
            for (remaining = format.precision + 1 - decimal.used + 1; --remaining;) {
                *--cursor = '0';
            }
        }
        for (remaining = decimal.used, digits = (char *)decimal.digitBytes + decimal.used;
             --remaining;) {
            *--cursor = *--digits;
        }
        if (format.precision || format.alternate) {
            *--cursor = '.';
        }
        *--cursor = *decimal.digitBytes;
        if (decimal.negative) {
            *--cursor = '-';
        } else if (format.sign == PRINTF_SIGN_PLUS) {
            *--cursor = '+';
        } else if (format.sign == PRINTF_SIGN_SPACE) {
            *--cursor = ' ';
        }
        break;
    case 'f':
    case 'F':
    fixedPoint:
        if ((fractionDigits = decimal.used - decimal.power10 - 1) < 0) {
            fractionDigits = 0;
        }
        if (fractionDigits > format.precision) {
            round_decimal(&decimal, decimal.used - (fractionDigits - format.precision));
            if ((fractionDigits = decimal.used - decimal.power10 - 1) < 0) {
                fractionDigits = 0;
            }
        }
        if ((integerDigits = decimal.power10 + 1) < 0) {
            integerDigits = 0;
        }
        if (integerDigits + fractionDigits > PRINTF_CONVERSION_MAX) {
            return 0;
        }
        digits = (char *)decimal.digitBytes + decimal.used;
        for (count = 0; count < format.precision - fractionDigits; ++count) {
            *--cursor = '0';
        }
        for (count = 0; count < fractionDigits && count < decimal.used; ++count) {
            *--cursor = *--digits;
        }
        for (; count < fractionDigits; ++count) {
            *--cursor = '0';
        }
        if (format.precision || format.alternate) {
            *--cursor = '.';
        }
        if (integerDigits) {
            for (count = 0; count < integerDigits - decimal.used; ++count) {
                *--cursor = '0';
            }
            for (; count < integerDigits; ++count) {
                *--cursor = *--digits;
            }
        } else {
            *--cursor = '0';
        }
        if (decimal.negative) {
            *--cursor = '-';
        } else if (format.sign == PRINTF_SIGN_PLUS) {
            *--cursor = '+';
        } else if (format.sign == PRINTF_SIGN_SPACE) {
            *--cursor = ' ';
        }
        break;
    }
    return cursor;
}
