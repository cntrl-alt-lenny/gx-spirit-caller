/* Formats a double as decimal text backwards from the end of a buffer (%e, %f and %g
 * conversions); returns the first character, or 0 when the precision or a tested length is over
 * PRINTF_CONVERSION_MAX. */
#include <runtime/intrinsics.h>

#include "game/base_ten.h"

#define CHAR_CLASS_UPPER 0x200

extern const unsigned short gCharClasses[];
extern char gNegativeInfinityUpper[], gMinusInfLowerText[], gUpperNegativeNanText[],
    gMinusNanLowerText[], gInfText[], gInfinityText[], gNanUpperString[], gNanStringLower[];
extern void round_decimal(BaseTen *d, int n);
extern void __num2dec(const DigitRequest *request, double value, BaseTen *out);

static inline int isUpper(int c) {
    return c < 0 || c >= 128 ? 0 : gCharClasses[c] & CHAR_CLASS_UPPER;
}

char *float2str(double value, char *end, PrintfFormat format) {
    BaseTen decimal;
    DigitRequest request;
    char *q;
    char *p;
    int n, count, sign;
    int integer, fraction;

    if (format.precision > PRINTF_CONVERSION_MAX) {
        return 0;
    }
    request.unk00 = 0;
    request.requestedDigits = BASE_TEN_DIGITS;
    __num2dec(&request, value, &decimal);
    q = (char *)decimal.digitBytes + decimal.used;
    while (decimal.used > 1 && *--q == '0') {
        --decimal.used;
        ++decimal.power10;
    }
    switch (*decimal.digitBytes) {
    case '0':
        decimal.power10 = 0;
        break;
    case 'I':
        if (value < 0) {
            p = end - 5;
            if (isUpper(format.conversion)) {
                __memcpy(p, gNegativeInfinityUpper, 5);
            } else {
                __memcpy(p, gMinusInfLowerText, 5);
            }
        } else {
            p = end - 4;
            if (isUpper(format.conversion)) {
                __memcpy(p, gInfText, 4);
            } else {
                __memcpy(p, gInfinityText, 4);
            }
        }
        return p;
    case 'N':
        if (decimal.negative) {
            p = end - 5;
            if (isUpper(format.conversion)) {
                __memcpy(p, gUpperNegativeNanText, 5);
            } else {
                __memcpy(p, gMinusNanLowerText, 5);
            }
        } else {
            p = end - 4;
            if (isUpper(format.conversion)) {
                __memcpy(p, gNanUpperString, 4);
            } else {
                __memcpy(p, gNanStringLower, 4);
            }
        }
        return p;
    }
    /* From the power of the last digit to the power of the first. */
    decimal.power10 += decimal.used - 1;
    p = end;
    *--p = 0;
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
        goto fixed_point;
    case 'e':
    case 'E':
    scientific:
        if (decimal.used > format.precision + 1) {
            round_decimal(&decimal, format.precision + 1);
        }
        n = decimal.power10;
        sign = '+';
        if (n < 0) {
            n = -n;
            sign = '-';
        }
        for (count = 0; n || count < 2; ++count) {
            *--p = n % 10 + '0';
            n /= 10;
        }
        *--p = sign;
        *--p = format.conversion;
        if (end - p + format.precision > PRINTF_CONVERSION_MAX) {
            return 0;
        }
        if (decimal.used < format.precision + 1) {
            for (n = format.precision + 1 - decimal.used + 1; --n;) {
                *--p = '0';
            }
        }
        for (n = decimal.used, q = (char *)decimal.digitBytes + decimal.used; --n;) {
            *--p = *--q;
        }
        if (format.precision || format.alternate) {
            *--p = '.';
        }
        *--p = *decimal.digitBytes;
        if (decimal.negative) {
            *--p = '-';
        } else if (format.sign == PRINTF_SIGN_PLUS) {
            *--p = '+';
        } else if (format.sign == PRINTF_SIGN_SPACE) {
            *--p = ' ';
        }
        break;
    case 'f':
    case 'F':
    fixed_point:
        if ((fraction = decimal.used - decimal.power10 - 1) < 0) {
            fraction = 0;
        }
        if (fraction > format.precision) {
            round_decimal(&decimal, decimal.used - (fraction - format.precision));
            if ((fraction = decimal.used - decimal.power10 - 1) < 0) {
                fraction = 0;
            }
        }
        if ((integer = decimal.power10 + 1) < 0) {
            integer = 0;
        }
        if (integer + fraction > PRINTF_CONVERSION_MAX) {
            return 0;
        }
        q = (char *)decimal.digitBytes + decimal.used;
        for (count = 0; count < format.precision - fraction; ++count) {
            *--p = '0';
        }
        for (count = 0; count < fraction && count < decimal.used; ++count) {
            *--p = *--q;
        }
        for (; count < fraction; ++count) {
            *--p = '0';
        }
        if (format.precision || format.alternate) {
            *--p = '.';
        }
        if (integer) {
            for (count = 0; count < integer - decimal.used; ++count) {
                *--p = '0';
            }
            for (; count < integer; ++count) {
                *--p = *--q;
            }
        } else {
            *--p = '0';
        }
        if (decimal.negative) {
            *--p = '-';
        } else if (format.sign == PRINTF_SIGN_PLUS) {
            *--p = '+';
        } else if (format.sign == PRINTF_SIGN_SPACE) {
            *--p = ' ';
        }
        break;
    }
    return p;
}
