/* Formats a double as decimal text backwards from the end of a buffer
 * (%e, %f and %g conversions); returns the first character, or 0 when the
 * result would not fit the conversion buffer. */
typedef struct {
    unsigned char justify, sign, precision, alternate, length, conversion;
    int width, digits;
} Format;

typedef struct {
    signed char negative;
    short power10;
    struct {
        unsigned char used;
        unsigned char digitBytes[32];
        unsigned char unk25;
    } mantissa;
} BaseTen;

typedef struct {
    char unk00;
    short requestedDigits;
} DigitRequest;

typedef struct {
    char s[5];
} S5;

typedef struct {
    char s[4];
} S4;

extern const unsigned short data_020c3660[];
extern S5 data_02102988, data_02102990, data_021029a0, data_021029a8;
extern S4 data_02102998, data_0210299c, data_021029b0, data_021029b4;
extern void round_decimal(BaseTen *, int);
extern void __num2dec(const DigitRequest *fmt, double value, BaseTen *d);

static inline int isUpper(int c) {
    return c < 0 || c >= 128 ? 0 : data_020c3660[c] & 0x200;
}

typedef struct {
    unsigned char s[2];
} S2;

static inline void copy5(char *dst, const S5 *src) {
    const unsigned char *in = (const unsigned char *)src;

    ((S2 *)dst)[0] = ((const S2 *)in)[0];
    ((S2 *)dst)[1] = ((const S2 *)in)[1];
    dst[4] = in[4];
}

static inline void copy4(char *dst, const S4 *src) {
    const S2 *in = (const S2 *)src;
    S2 *out = (S2 *)dst;

    *out++ = *in++;
    *out = *in;
}

char *float2str(double value, char *end, Format format) {
    BaseTen d;
    DigitRequest form;
    char *q;
    char *p;
    int n, count, sign;
    int integer, fraction;

    if (format.digits > 509) {
        return 0;
    }
    form.unk00 = 0;
    form.requestedDigits = 32;
    __num2dec(&form, value, &d);
    q = (char *)d.mantissa.digitBytes + d.mantissa.used;
    while (d.mantissa.used > 1 && *--q == '0') {
        --d.mantissa.used;
        ++d.power10;
    }
    switch (*d.mantissa.digitBytes) {
    case '0':
        d.power10 = 0;
        break;
    case 'I':
        if (value < 0) {
            p = end - 5;
            if (isUpper(format.conversion)) {
                copy5(p, &data_02102988);
            } else {
                copy5(p, &data_02102990);
            }
        } else {
            p = end - 4;
            if (isUpper(format.conversion)) {
                copy4(p, &data_02102998);
            } else {
                copy4(p, &data_0210299c);
            }
        }
        return p;
    case 'N':
        if (d.negative) {
            p = end - 5;
            if (isUpper(format.conversion)) {
                copy5(p, &data_021029a0);
            } else {
                copy5(p, &data_021029a8);
            }
        } else {
            p = end - 4;
            if (isUpper(format.conversion)) {
                copy4(p, &data_021029b0);
            } else {
                copy4(p, &data_021029b4);
            }
        }
        return p;
    }
    d.power10 += d.mantissa.used - 1;
    p = end;
    *--p = 0;
    switch (format.conversion) {
    case 'g':
    case 'G':
        if (d.mantissa.used > format.digits) {
            round_decimal(&d, format.digits);
        }
        if (d.power10 < -4 || d.power10 >= format.digits) {
            if (format.alternate) {
                --format.digits;
            } else {
                format.digits = d.mantissa.used - 1;
            }
            if (format.conversion == 'g') {
                format.conversion = 'e';
            } else {
                format.conversion = 'E';
            }
            goto scientific;
        }
        if (format.alternate) {
            format.digits -= d.power10 + 1;
        } else if ((format.digits = d.mantissa.used - (d.power10 + 1)) < 0) {
            format.digits = 0;
        }
        goto fixed_point;
    case 'e':
    case 'E':
    scientific:
        if (d.mantissa.used > format.digits + 1) {
            round_decimal(&d, format.digits + 1);
        }
        n = d.power10;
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
        if (end - p + format.digits > 509) {
            return 0;
        }
        if (d.mantissa.used < format.digits + 1) {
            for (n = format.digits + 1 - d.mantissa.used + 1; --n;) {
                *--p = '0';
            }
        }
        for (n = d.mantissa.used, q = (char *)d.mantissa.digitBytes + d.mantissa.used; --n;) {
            *--p = *--q;
        }
        if (format.digits || format.alternate) {
            *--p = '.';
        }
        *--p = *d.mantissa.digitBytes;
        if (d.negative) {
            *--p = '-';
        } else if (format.sign == 1) {
            *--p = '+';
        } else if (format.sign == 2) {
            *--p = ' ';
        }
        break;
    case 'f':
    case 'F':
    fixed_point:
        if ((fraction = d.mantissa.used - d.power10 - 1) < 0) {
            fraction = 0;
        }
        if (fraction > format.digits) {
            round_decimal(&d, d.mantissa.used - (fraction - format.digits));
            if ((fraction = d.mantissa.used - d.power10 - 1) < 0) {
                fraction = 0;
            }
        }
        if ((integer = d.power10 + 1) < 0) {
            integer = 0;
        }
        if (integer + fraction > 509) {
            return 0;
        }
        q = (char *)d.mantissa.digitBytes + d.mantissa.used;
        for (count = 0; count < format.digits - fraction; ++count) {
            *--p = '0';
        }
        for (count = 0; count < fraction && count < d.mantissa.used; ++count) {
            *--p = *--q;
        }
        for (; count < fraction; ++count) {
            *--p = '0';
        }
        if (format.digits || format.alternate) {
            *--p = '.';
        }
        if (integer) {
            for (count = 0; count < integer - d.mantissa.used; ++count) {
                *--p = '0';
            }
            for (; count < integer; ++count) {
                *--p = *--q;
            }
        } else {
            *--p = '0';
        }
        if (d.negative) {
            *--p = '-';
        } else if (format.sign == 1) {
            *--p = '+';
        } else if (format.sign == 2) {
            *--p = ' ';
        }
        break;
    }
    return p;
}
