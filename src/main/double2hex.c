typedef struct {
    unsigned char mode, sign, pad, alternate, length, conversion;
    unsigned short reserved;
    int width, precision;
} Format;

typedef struct {
    unsigned char unk00;
    short requestedDigits;
} DigitRequest;

typedef struct {
    signed char negative;
    short power10;
    unsigned char used;
    unsigned char digitBytes[32];
} BaseTen;

typedef struct {
    char bytes[6];
} S6;

typedef struct {
    char bytes[5];
} S5;

typedef struct {
    char bytes[4];
} S4;

extern void *__memcpy(void *, const void *, unsigned long);
extern S6 data_02102a60;
extern S5 data_02102a68, data_02102a70, data_02102a80, data_02102a88;
extern S4 data_02102a78, data_02102a7c, data_02102a90, data_02102a94;
extern void __num2dec(const DigitRequest *fmt, double value, BaseTen *p);
extern double func_020b005c(double value);
extern char *long2str(int value, char *end, Format format);

char *double2hex(double value, char *end, Format format) {
    DigitRequest df;
    Format ef;
    BaseTen dec;
    int i;
    signed char *bytes;
    unsigned char *bits;
    int remaining;
    int bit;
    unsigned char digit;
    signed char temp;
    unsigned int exponent;
    char *p;
    double number = value;

    if (format.precision > 0x1fd) {
        return 0;
    }
    df.unk00 = 0;
    df.requestedDigits = 32;
    __num2dec(&df, number, &dec);
    if (0.0 == func_020b005c(value)) {
        p = end - 6;
        __memcpy(p, &data_02102a60, 6);
        return p;
    }
    if (dec.digitBytes[0] == 'I') {
        if (dec.negative) {
            p = end - 5;
            if (format.conversion == 'A') {
                __memcpy(p, &data_02102a68, 5);
                return p;
            } else {
                __memcpy(p, &data_02102a70, 5);
                return p;
            }
        } else {
            p = end - 4;
            if (format.conversion == 'A') {
                __memcpy(p, &data_02102a78, 4);
                return p;
            } else {
                __memcpy(p, &data_02102a7c, 4);
                return p;
            }
        }
    }
    if (dec.digitBytes[0] == 'N') {
        if (dec.negative) {
            p = end - 5;
            if (format.conversion == 'A') {
                __memcpy(p, &data_02102a80, 5);
                return p;
            } else {
                __memcpy(p, &data_02102a88, 5);
                return p;
            }
        } else {
            p = end - 4;
            if (format.conversion == 'A') {
                __memcpy(p, &data_02102a90, 4);
                return p;
            } else {
                __memcpy(p, &data_02102a94, 4);
                return p;
            }
        }
    }
    ef.mode = 1;
    ef.sign = 1;
    ef.pad = 0;
    ef.alternate = 0;
    ef.length = 0;
    ef.width = 0;
    ef.precision = 1;
    ef.conversion = 'd';
    bytes = (signed char *)&value;
    for (i = 0; i < 4; i++) {
        temp = bytes[i];
        bytes[i] = bytes[7 - i];
        bytes[7 - i] = temp;
    }
    exponent = (unsigned int)((unsigned char *)&value)[0] << 25;
    exponent |= (unsigned int)((unsigned char *)&value)[1] << 17;
    exponent = (exponent >> 21) & 0x7ff;
    p = long2str(exponent - 0x3ff, end, ef);
    if (format.conversion == 'a') {
        *--p = 'p';
    } else {
        *--p = 'P';
    }
    bits = (unsigned char *)&value;
    bit = format.precision * 4 + 11;
    for (remaining = format.precision; remaining >= 1; remaining--, bit -= 4) {
        if (bit < 64) {
            digit = bits[bit >> 3] >> (7 - (bit & 7));
            if ((bit & ~7) != ((bit - 4) & ~7)) {
                digit |= (bits[(bit >> 3) - 1] << 8) >> (7 - (bit & 7));
            }
            digit &= 15;
            if (digit < 10) {
                digit += '0';
            } else if (format.conversion == 'a') {
                digit += 0x57;
            } else {
                digit += 0x37;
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
    if (dec.negative) {
        *--p = '-';
    } else if (format.sign == 1) {
        *--p = '+';
    } else if (format.sign == 2) {
        *--p = ' ';
    }
    return p;
}
