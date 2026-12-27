typedef struct {
    signed char negative;
    short power10;
    unsigned char used;
    unsigned char digitBytes[32];
} BaseTen;

typedef struct {
    unsigned char unk00;
    short requestedDigits;
} DigitRequest;

typedef struct {
    unsigned char a, sign, b, alternate, c, d;
    unsigned short conversion;
    int width, precision;
} Format;

extern void __num2dec(const DigitRequest *fmt, double value, BaseTen *);
extern void round_decimal__wide(BaseTen *value, int);
extern int func_020aace8(const char *);
extern int mbstowcs(unsigned short *dst, const char *src, unsigned int size);
extern unsigned short *wcscpy(unsigned short *dst, const unsigned short *src);
extern unsigned short data_020c3898[];
extern unsigned short data_021029d0[], data_021029dc[], data_021029e8[], data_021029f0[];
extern unsigned short data_021029f8[], data_02102a04[], data_02102a10[], data_02102a18[];

unsigned short *float2str__wide(double value, unsigned short *end, Format fmt) {
    DigitRequest form;
    BaseTen dec;
    char buffer[512];
    char *p, *q;
    unsigned short *result;
    int precision = fmt.precision;
    unsigned short conversion = fmt.conversion;
    unsigned char alternate = fmt.alternate;
    unsigned char sign = fmt.sign;
    int exponent, count, integer, fraction, i, j;
    int expSign;

    if (precision > 509) {
        return 0;
    }
    form.unk00 = 0;
    form.requestedDigits = 32;
    __num2dec(&form, value, &dec);
    p = (char *)dec.digitBytes + dec.used;
    while (dec.used > 1 && *--p == '0') {
        --dec.used;
        ++dec.power10;
    }
    switch ((unsigned char)dec.digitBytes[0]) {
    case '0':
        dec.power10 = 0;
        break;
    case 'I':
        if (value < 0.0) {
            result = end - 5;
            if ((conversion < 128 ? (data_020c3898[conversion] & 0x200) : 0)) {
                wcscpy(result, data_021029d0);
            } else {
                wcscpy(result, data_021029dc);
            }
        } else {
            result = end - 4;
            if ((conversion < 128 ? (data_020c3898[conversion] & 0x200) : 0)) {
                wcscpy(result, data_021029e8);
            } else {
                wcscpy(result, data_021029f0);
            }
        }
        return result;
    case 'N':
        if (dec.negative) {
            result = end - 5;
            if ((conversion < 128 ? (data_020c3898[conversion] & 0x200) : 0)) {
                wcscpy(result, data_021029f8);
            } else {
                wcscpy(result, data_02102a04);
            }
        } else {
            result = end - 4;
            if ((conversion < 128 ? (data_020c3898[conversion] & 0x200) : 0)) {
                wcscpy(result, data_02102a10);
            } else {
                wcscpy(result, data_02102a18);
            }
        }
        return result;
    }
    dec.power10 = dec.power10 + (dec.used - 1);
    p = buffer + 512;
    --p;
    *p = 0;
    switch (conversion) {
    case 'g':
    case 'G':
        if (dec.used > precision) {
            round_decimal__wide(&dec, precision);
        }
        if (dec.power10 < -4 || dec.power10 >= precision) {
            if (alternate) {
                --precision;
            } else {
                precision = dec.used - 1;
            }
            if (conversion == 'g') {
                conversion = 'e';
            } else {
                conversion = 'E';
            }
        } else {
            if (alternate) {
                precision -= dec.power10 + 1;
            } else {
                precision = dec.used - (dec.power10 + 1);
                if (precision < 0) {
                    precision = 0;
                }
            }
            goto fixed_format;
        }
    case 'e':
    case 'E':
        if (dec.used > precision + 1) {
            round_decimal__wide(&dec, precision + 1);
        }
        exponent = dec.power10;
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
        if (buffer - p + precision > 509) {
            return 0;
        }
        if (dec.used < precision + 1) {
            i = precision + 2 - dec.used;
            while (--i) {
                *--p = '0';
            }
        }
        q = (char *)dec.digitBytes + dec.used;
        i = dec.used - 1;
        while (i != 0) {
            *--p = *--q;
            --i;
        }
        if (precision != 0 || alternate != 0) {
            *--p = '.';
        }
        *--p = (unsigned char)dec.digitBytes[0];
        if (dec.negative) {
            *--p = '-';
        } else if (sign == 1) {
            *--p = '+';
        } else if (sign == 2) {
            *--p = ' ';
        }
        break;
    case 'f':
    case 'F':
    fixed_format:
        exponent = dec.power10;
        fraction = dec.used - exponent - 1;
        if (fraction < 0) {
            fraction = 0;
        }
        if (fraction > precision) {
            round_decimal__wide(&dec, dec.used - (fraction - precision));
            exponent = dec.power10;
            fraction = dec.used - exponent - 1;
            if (fraction < 0) {
                fraction = 0;
            }
        }
        integer = exponent + 1;
        if (integer < 0) {
            integer = 0;
        }
        if (integer + fraction > 509) {
            return 0;
        }
        q = (char *)dec.digitBytes + dec.used;
        count = precision - fraction;
        for (i = 0; i < count; ++i) {
            *--p = '0';
        }
        for (j = 0; j < fraction && j < dec.used; ++j) {
            *--p = *--q;
        }
        for (; j < fraction; ++j) {
            *--p = '0';
        }
        if (precision != 0 || alternate != 0) {
            *--p = '.';
        }
        if (integer) {
            for (i = 0; i < integer - dec.used; ++i) {
                *--p = '0';
            }
            for (; i < integer; ++i) {
                *--p = *--q;
            }
        } else {
            *--p = '0';
        }
        if (dec.negative) {
            *--p = '-';
        } else if (sign == 1) {
            *--p = '+';
        } else if (sign == 2) {
            *--p = ' ';
        }
        break;
    }
    result = end - func_020aace8(p) - 1;
    mbstowcs(result, p, func_020aace8(p));
    return result;
}
