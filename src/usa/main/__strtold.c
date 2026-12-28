#include "game/string_source.h"

typedef unsigned char u8;
typedef struct {
    signed char negative;
    char unk01;
    short power10;
    struct {
        u8 used;
        u8 digitBytes[32];
        u8 unk25;
    } mantissa;
} BaseTen;

typedef struct {
    char text[9];
} String9;

typedef struct {
    char text[5];
} String5;

extern u8 gUpperCaseTable[];
extern unsigned short gCharClasses[];
extern const String5 gNanString; /* "NAN(" */
extern const String9 gStrtoldInfinity; /* "INFINITY" */
extern int gFloatInfinity; /* the bits of +infinity as a float */
extern double gDoubleInfinity; /* nan(): the definition does not read the NaN text */
extern double nan(const char *tag);
extern double __dec2num(BaseTen *);
extern double _f2d(float);
extern float _fsub(float, float);
#define CLASS(c,mask) (((c)<0 || (c)>=128) ? 0 : (gCharClasses[(c)] & (mask)))
#define UPPER(c) (((c)<0 || (c)>=128) ? (c) : gUpperCaseTable[(c)])
#define NEXT() (count++, read(ctx,0,0))

typedef struct {
    u8 b[8];
} Bytes8;

double __strtold(int max, CharSource read, void *ctx, int *consumed, int *overflow) {
    Bytes8 hex;
    int c;
    int hexstate = 0;
    int count = 0;
    int spaces = 0;
    int state = 1;
    BaseTen decimal = { 0 };
    int negative = 0;
    int expnegative = 0;
    int exponent = 0;
    int excess = 0;
    int signcount = 0;
    u8 *hexptr;
    int hexexponent = 0;
    int hexnegative = 0;
    unsigned long hexdigits = 0;
    int hexindex;
    unsigned long maxdigits;
    double value;

    *overflow = 0;
    c = NEXT();
    while (count <= max && c != -1 && !(state & 0x1800)) {
        switch (state) {
        case 1:
            if (CLASS(c, 0x100)) {
                c = read(ctx, 0, 0);
                spaces++;
            } else {
                switch (UPPER(c)) {
                case '-':
                    negative = 1;
                case '+':
                    c = NEXT();
                    signcount = 1;
                    break;
                case 'I':
                    c = NEXT();
                    state = 0x4000;
                    break;
                case 'N':
                    c = NEXT();
                    state = 0x2000;
                    break;
                default:
                    state = 2;
                    break;
                }
            }
            break;
            case 0x4000: {
                int i = 1;
                String9 infcopy = gStrtoldInfinity;
                while (i < 8 && infcopy.text[i] == UPPER(c)) {
                    i++;
                    c = NEXT();
                }
                if (i == 3 || i == 8) {
                    value = negative ? _f2d(_fsub(0.0f, *(float *)&gFloatInfinity))
                                     : _f2d(*(float *)&gFloatInfinity);
                    *consumed = spaces + i + signcount;
                    return value;
                }
                state = 0x1000;
                break;
            }
            case 0x2000: {
                int i = 1, n = 0;
                String5 nancopy = gNanString;

                {
                    char payload[32] = { 0 };
                    while (i < 4 && nancopy.text[i] == UPPER(c)) {
                        i++;
                        c = NEXT();
                    }
                    if (i == 3 || i == 4) {
                        if (i == 4) {
                            while (n < 32 && (CLASS(c, 8) || CLASS(c, 1) || c == '.')) {
                                payload[n++] = c;
                                c = NEXT();
                            }
                            if (c != ')') {
                                state = 0x1000;
                                break;
                            }
                            n++;
                        }
                        payload[n] = 0;
                        value = negative ? 0.0 - nan(payload) : nan(payload);
                        *consumed = spaces + i + n + signcount;
                        return value;
                    }
                    state = 0x1000;
                    break;
                }
            }
        case 2:
            if (c == '.') {
                state = 0x10;
                c = NEXT();
            } else if (!CLASS(c, 8)) {
                state = 0x1000;
            } else if (c == '0') {
                c = NEXT();
                if (UPPER(c) == 'X') {
                    state = 0x8000;
                    hexstate = 1;
                } else {
                    state = 4;
                }
            } else {
                state = 8;
            }
            break;
        case 4:
            if (c == '0') {
                c = NEXT();
            } else {
                state = 8;
            }
            break;
        case 8:
            if (!CLASS(c, 8)) {
                if (c == '.') {
                    state = 0x20;
                    c = NEXT();
                } else {
                    state = 0x40;
                }
            } else {
                if (decimal.mantissa.used < 20) {
                    decimal.mantissa.digitBytes[decimal.mantissa.used++] = c;
                } else {
                    excess++;
                }
                c = NEXT();
            }
            break;
        case 0x10:
            if (!CLASS(c, 8)) {
                state = 0x1000;
            } else {
                state = 0x20;
            }
            break;
        case 0x20:
            if (!CLASS(c, 8)) {
                state = 0x40;
            } else {
                if (decimal.mantissa.used < 20) {
                    if (c != '0' || decimal.mantissa.used != 0) {
                        decimal.mantissa.digitBytes[decimal.mantissa.used++] = c;
                    }
                    excess--;
                }
                c = NEXT();
            }
            break;
        case 0x40:
            if (UPPER(c) == 'E') {
                state = 0x80;
                c = NEXT();
            } else {
                state = 0x800;
            }
            break;
        case 0x80:
            if (c == '+') {
                c = NEXT();
            } else if (c == '-') {
                c = NEXT();
                expnegative = 1;
            }
            state = 0x100;
            break;
        case 0x100:
            if (!CLASS(c, 8)) {
                state = 0x1000;
            } else if (c == '0') {
                state = 0x200;
                c = NEXT();
            } else {
                state = 0x400;
            }
            break;
        case 0x200:
            if (c == '0') {
                c = NEXT();
            } else {
                state = 0x400;
            }
            break;
        case 0x400:
            if (!CLASS(c, 8)) {
                state = 0x800;
            } else {
                exponent = 10 * exponent + (c - '0');
                if (exponent > 32767) {
                    *overflow = 1;
                }
                c = NEXT();
            }
            break;
        case 0x8000:
            switch (hexstate) {
                case 1: {
                    hexptr = (u8 *)&hex;
                    hexptr[0] = 0;
                    hexptr[1] = 0;
                    hexptr[2] = 0;
                    hexptr[3] = 0;
                    hexptr[4] = 0;
                    hexptr[5] = 0;
                    hexptr[6] = 0;
                    hexptr[7] = 0;
                    maxdigits = 14;
                    hexdigits = 0;
                    hexindex = 0;
                    hexstate = 2;
                    c = NEXT();
                    break;
                }
            case 2:
                if (c == '0') {
                    c = NEXT();
                } else {
                    hexstate = 4;
                }
                break;
            case 4:
                if (!CLASS(c, 0x400)) {
                    if (c == '.') {
                        hexstate = 8;
                        c = NEXT();
                    } else {
                        hexstate = 0x10;
                    }
                } else if (hexdigits < maxdigits) {
                    u8 b, digit;
                    int u;

                    hexdigits++;
                    b = hexptr[hexindex / 2];
                    u = UPPER(c);
                    if (u >= 'A') {
                        u = u - 55;
                    } else {
                        u = u - 48;
                    }
                    digit = u;
                    if (hexindex % 2) {
                        b |= digit;
                    } else {
                        b |= (u8)(digit << 4);
                    }
                    hexptr[hexindex++ / 2] = b;
                    c = NEXT();
                } else {
                    c = NEXT();
                }
                break;
            case 8:
                if (!CLASS(c, 0x400)) {
                    hexstate = 0x10;
                } else if (hexdigits < maxdigits) {
                    u8 b, digit;
                    int u;

                    b = hexptr[hexindex / 2];
                    u = UPPER(c);
                    if (u >= 'A') {
                        u = u - 55;
                    } else {
                        u = u - 48;
                    }
                    digit = u;
                    if (hexindex % 2) {
                        b |= digit;
                    } else {
                        b |= (u8)(digit << 4);
                    }
                    hexptr[hexindex++ / 2] = b;
                    c = NEXT();
                } else {
                    c = NEXT();
                }
                break;
            case 0x10:
                if (UPPER(c) == 'P') {
                    hexstate = 0x20;
                    c = NEXT();
                } else {
                    state = 0x800;
                }
                break;
            case 0x20:
                if (c == '-') {
                    hexnegative = 1;
                } else if (c != '+') {
                    read(ctx, c, 1);
                    count--;
                }
                hexstate = 0x40;
                c = NEXT();
                break;
            case 0x40:
                if (!CLASS(c, 8)) {
                    state = 0x1000;
                } else if (c == '0') {
                    hexstate = 0x80;
                    c = NEXT();
                } else {
                    hexstate = 0x100;
                }
                break;
            case 0x80:
                if (c == '0') {
                    c = NEXT();
                } else {
                    hexstate = 0x100;
                }
                break;
            case 0x100:
                if (!CLASS(c, 8)) {
                    state = 0x800;
                }
                /* The original tests exponent here, not hexexponent. */
                else {
                    hexexponent = 10 * hexexponent + (c - '0');
                    if (exponent > 32767) {
                        *overflow = 1;
                    }
                    c = NEXT();
                }
                break;
            }
            break;
        }
    }
    {
        int invalid;

        if (state != 0x8000) {
            invalid = !(state & 0xe2c);
        } else {
            invalid = (count - 1 <= 2 || !(hexstate & 0x18e));
        }
        if (invalid) {
            *consumed = 0;
        } else {
            *consumed = count - 1 + spaces;
        }
    }
    read(ctx, c, 1);
    if (hexstate == 0) {
        int n;
        u8 *p;

        if (expnegative) {
            exponent = -exponent;
        }
        n = decimal.mantissa.used;
        p = decimal.mantissa.digitBytes + n;
        while (n-- != 0 && *--p == '0') {
            excess++;
        }
        decimal.mantissa.used = n + 1;
        if (decimal.mantissa.used == 0) {
            decimal.mantissa.digitBytes[decimal.mantissa.used++] = '0';
        }
        exponent += excess;
        if (exponent < -32768 || exponent > 32767) {
            *overflow = 1;
        }
        if (*overflow) {
            if (expnegative) {
                return 0.0;
            }
            if (!negative) {
                return gDoubleInfinity;
            }
            return 0.0 - gDoubleInfinity;
        }
        decimal.power10 = exponent;
        value = __dec2num(&decimal);
        if (value != 0.0 && value < 0x1p-1022) {
            *overflow = 1;
        } else if (value > 0x1.fffffffffffffp1023) {
            *overflow = 1;
            value = gDoubleInfinity;
        }
        if (negative && (state & 0xe2c)) {
            value = 0.0 - value;
        }
        return value;
    } else {
        unsigned int k;
        unsigned int i, j;
        double result;
        u8 *bytes = (u8 *)&result;
        int shift;
        u8 carry;
        int swap;

        if (hexnegative) {
            hexexponent = -hexexponent;
        }
        hexexponent += hexdigits << 2;
        k = 0;
        while (k < 4 && !(hex.b[0] & (0x80 >> k))) {
            k++;
            hexexponent--;
        }
        shift = k + 1;
        if (shift != 0) {
            carry = 0;
            for (hexptr = &hex.b[7]; hexptr >= (u8 *)&hex; hexptr--) {
                u8 b = *hexptr;

                *hexptr = carry | (b << shift);
                carry = b >> (8 - shift);
            }
        }
        bytes[0] = 0;
        bytes[1] = 0;
        bytes[2] = 0;
        bytes[3] = 0;
        bytes[4] = 0;
        bytes[5] = 0;
        bytes[6] = 0;
        bytes[7] = 0;
        for (i = 0, j = 12, k = 1; i < 52; j += 8, i += 8) {
            u8 b = hex.b[i / 8];

            if (i + 8 > 52) {
                b &= 0xff << (52 - i);
            }
            bytes[k] |= (u8)(b >> (j % 8));
            k++;
            bytes[k] |= (u8)(b << (8 - j % 8));
        }
        hexexponent += 1022;
        if (hexexponent & -2048) {
            *overflow = 1;
            return 0.0;
        }
        bytes[0] |= ((unsigned int)hexexponent << 21) >> 25;
        bytes[1] |= ((unsigned int)hexexponent << 21) >> 17;
        if (negative) {
            bytes[0] |= 0x80;
        }
        for (swap = 0; swap < 4; swap++) {
            u8 b = bytes[swap];

            bytes[swap] = bytes[7 - swap];
            bytes[7 - swap] = b;
        }
        return *(double *)bytes;
    }
}
