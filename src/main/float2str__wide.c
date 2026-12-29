/* float2str for the wide printf: writes the number as bytes in a buffer on the stack, then
 * widens it to end just before `end`. Returns the first character, or 0 when the precision or a
 * tested length is over PRINTF_CONVERSION_MAX. */
#include "game/base_ten.h"

#define CHAR_CLASS_UPPER 0x200

extern void __num2dec(const DigitRequest *request, double value, BaseTen *out);
extern void round_decimal__wide(BaseTen *value, int n);
extern int Runtime_GetStringLength(const char *s); /* the length of a text */
extern unsigned int mbstowcs(unsigned short *dst, const char *src, unsigned int size);
extern unsigned short *wcscpy(unsigned short *dst, const unsigned short *src);
extern const unsigned short gWideCharClasses[];
extern unsigned short gWideUpperNegativeInfText[], gWideNegativeInfinityLower[], gWideInfString[],
    gWideInfinityText[];
extern unsigned short gWideNegativeNanUpperText[], gWideNegativeNanLowerText[]; /* L"-NAN", L"-nan" */
extern unsigned short gWideNanText[], gWideNanLowerText[];

unsigned short *float2str__wide(double value, unsigned short *end, WidePrintfFormat format) {
    DigitRequest request;
    BaseTen decimal;
    char buffer[512];
    char *p, *q;
    unsigned short *result;
    int precision = format.precision;
    unsigned short conversion = format.conversion;
    unsigned char alternate = format.alternate;
    unsigned char sign = format.sign;
    int exponent, count, integer, fraction, i, j;
    int expSign;

    if (precision > PRINTF_CONVERSION_MAX) {
        return 0;
    }
    request.unk00 = 0;
    request.requestedDigits = BASE_TEN_DIGITS;
    __num2dec(&request, value, &decimal);
    p = (char *)decimal.digitBytes + decimal.used;
    while (decimal.used > 1 && *--p == '0') {
        --decimal.used;
        ++decimal.power10;
    }
    switch (decimal.digitBytes[0]) {
    case '0':
        decimal.power10 = 0;
        break;
    case 'I':
        if (value < 0.0) {
            result = end - 5;
            if ((conversion < 128 ? (gWideCharClasses[conversion] & CHAR_CLASS_UPPER) : 0)) {
                wcscpy(result, gWideUpperNegativeInfText);
            } else {
                wcscpy(result, gWideNegativeInfinityLower);
            }
        } else {
            result = end - 4;
            if ((conversion < 128 ? (gWideCharClasses[conversion] & CHAR_CLASS_UPPER) : 0)) {
                wcscpy(result, gWideInfString);
            } else {
                wcscpy(result, gWideInfinityText);
            }
        }
        return result;
    case 'N':
        if (decimal.negative) {
            result = end - 5;
            if ((conversion < 128 ? (gWideCharClasses[conversion] & CHAR_CLASS_UPPER) : 0)) {
                wcscpy(result, gWideNegativeNanUpperText);
            } else {
                wcscpy(result, gWideNegativeNanLowerText);
            }
        } else {
            result = end - 4;
            if ((conversion < 128 ? (gWideCharClasses[conversion] & CHAR_CLASS_UPPER) : 0)) {
                wcscpy(result, gWideNanText);
            } else {
                wcscpy(result, gWideNanLowerText);
            }
        }
        return result;
    }
    /* From the power of the last digit to the power of the first. */
    decimal.power10 = decimal.power10 + (decimal.used - 1);
    p = buffer + 512;
    --p;
    *p = 0;
    switch (conversion) {
    case 'g':
    case 'G':
        if (decimal.used > precision) {
            round_decimal__wide(&decimal, precision);
        }
        if (decimal.power10 < -4 || decimal.power10 >= precision) {
            if (alternate) {
                --precision;
            } else {
                precision = decimal.used - 1;
            }
            if (conversion == 'g') {
                conversion = 'e';
            } else {
                conversion = 'E';
            }
        } else {
            if (alternate) {
                precision -= decimal.power10 + 1;
            } else {
                precision = decimal.used - (decimal.power10 + 1);
                if (precision < 0) {
                    precision = 0;
                }
            }
            goto fixed_format;
        }
    case 'e':
    case 'E':
        if (decimal.used > precision + 1) {
            round_decimal__wide(&decimal, precision + 1);
        }
        exponent = decimal.power10;
        expSign = '+';
        count = 0;
        if (exponent < 0) {
            exponent = -exponent;
            expSign = '-';
        }
        while (exponent != 0 || count < 2) {
            *--p = exponent % 10 + '0';
            exponent /= 10;
            ++count;
        }
        p[-1] = expSign;
        p -= 2;
        *p = conversion;
        if (buffer - p + precision > PRINTF_CONVERSION_MAX) {
            return 0;
        }
        if (decimal.used < precision + 1) {
            i = precision + 2 - decimal.used;
            while (--i) {
                *--p = '0';
            }
        }
        q = (char *)decimal.digitBytes + decimal.used;
        i = decimal.used - 1;
        while (i != 0) {
            *--p = *--q;
            --i;
        }
        if (precision != 0 || alternate != 0) {
            *--p = '.';
        }
        *--p = decimal.digitBytes[0];
        if (decimal.negative) {
            *--p = '-';
        } else if (sign == PRINTF_SIGN_PLUS) {
            *--p = '+';
        } else if (sign == PRINTF_SIGN_SPACE) {
            *--p = ' ';
        }
        break;
    case 'f':
    case 'F':
    fixed_format:
        exponent = decimal.power10;
        fraction = decimal.used - exponent - 1;
        if (fraction < 0) {
            fraction = 0;
        }
        if (fraction > precision) {
            round_decimal__wide(&decimal, decimal.used - (fraction - precision));
            exponent = decimal.power10;
            fraction = decimal.used - exponent - 1;
            if (fraction < 0) {
                fraction = 0;
            }
        }
        integer = exponent + 1;
        if (integer < 0) {
            integer = 0;
        }
        if (integer + fraction > PRINTF_CONVERSION_MAX) {
            return 0;
        }
        q = (char *)decimal.digitBytes + decimal.used;
        count = precision - fraction;
        for (i = 0; i < count; ++i) {
            *--p = '0';
        }
        for (j = 0; j < fraction && j < decimal.used; ++j) {
            *--p = *--q;
        }
        for (; j < fraction; ++j) {
            *--p = '0';
        }
        if (precision != 0 || alternate != 0) {
            *--p = '.';
        }
        if (integer) {
            for (i = 0; i < integer - decimal.used; ++i) {
                *--p = '0';
            }
            for (; i < integer; ++i) {
                *--p = *--q;
            }
        } else {
            *--p = '0';
        }
        if (decimal.negative) {
            *--p = '-';
        } else if (sign == PRINTF_SIGN_PLUS) {
            *--p = '+';
        } else if (sign == PRINTF_SIGN_SPACE) {
            *--p = ' ';
        }
        break;
    }
    result = end - Runtime_GetStringLength(p) - 1;
    mbstowcs(result, p, Runtime_GetStringLength(p));
    return result;
}
