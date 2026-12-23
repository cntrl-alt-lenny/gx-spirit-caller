typedef struct { signed char sign; short exponent; unsigned char length; unsigned char digits[32]; } Decimal;
typedef struct { unsigned char style; short digits; } DecForm;
typedef struct { unsigned char a, sign, b, alternate, c, d; unsigned short conversion; int width, precision; } Format;
extern void func_020b10e0(DecForm *, double, Decimal *);
extern void func_020add04(Decimal *, int);
extern int func_020aaddc(const char *);
extern int func_020a7268(unsigned short *, const char *, unsigned int);
extern unsigned short *func_020aee58(unsigned short *, const unsigned short *);
extern unsigned short data_020c398c[];
extern unsigned short data_02102ab0[], data_02102abc[], data_02102ac8[], data_02102ad0[];
extern unsigned short data_02102ad8[], data_02102ae4[], data_02102af0[], data_02102af8[];
unsigned short *func_020ade28(double value, unsigned short *end, Format fmt) {
    DecForm form;
    Decimal dec;
    char buffer[512];
    char *p, *q;
    unsigned short *result;
    int precision = fmt.precision;
    unsigned short conversion = fmt.conversion;
    unsigned char alternate = fmt.alternate;
    unsigned char sign = fmt.sign;
    int exponent, count, integer, fraction, i, j;
    int expSign;
    if (precision > 509) return 0;
    form.style = 0;
    form.digits = 32;
    func_020b10e0(&form, value, &dec);
    p = (char *)dec.digits + dec.length;
    while (dec.length > 1 && *--p == '0') {
        --dec.length;
        ++dec.exponent;
    }
    switch ((unsigned char)dec.digits[0]) {
    case '0': dec.exponent = 0; break;
    case 'I':
        if (value < 0.0) {
            result = end - 5;
            if ((conversion < 128 ? (data_020c398c[conversion] & 0x200) : 0)) func_020aee58(result, data_02102ab0);
            else func_020aee58(result, data_02102abc);
        } else {
            result = end - 4;
            if ((conversion < 128 ? (data_020c398c[conversion] & 0x200) : 0)) func_020aee58(result, data_02102ac8);
            else func_020aee58(result, data_02102ad0);
        }
        return result;
    case 'N':
        if (dec.sign) {
            result = end - 5;
            if ((conversion < 128 ? (data_020c398c[conversion] & 0x200) : 0)) func_020aee58(result, data_02102ad8);
            else func_020aee58(result, data_02102ae4);
        } else {
            result = end - 4;
            if ((conversion < 128 ? (data_020c398c[conversion] & 0x200) : 0)) func_020aee58(result, data_02102af0);
            else func_020aee58(result, data_02102af8);
        }
        return result;
    }
    dec.exponent = dec.exponent + (dec.length - 1);
    p = buffer + 512; --p;
    *p = 0;
    switch (conversion) {
    case 'g': case 'G':
        if (dec.length > precision) func_020add04(&dec, precision);
        if (dec.exponent < -4 || dec.exponent >= precision) {
            if (alternate) --precision;
            else precision = dec.length - 1;
            if (conversion == 'g') conversion = 'e'; else conversion = 'E';
        } else {
            if (alternate) precision -= dec.exponent + 1;
            else {
                precision = dec.length - (dec.exponent + 1);
                if (precision < 0) precision = 0;
            }
            goto fixed_format;
        }
    case 'e': case 'E':
            if (dec.length > precision + 1) func_020add04(&dec, precision + 1);
            exponent = dec.exponent;
            expSign = '+';
            count = 0;
            if (exponent < 0) { exponent = -exponent; expSign = '-'; }
            while (exponent != 0 || count < 2) {
                *--p = exponent % 10 + '0';
                exponent /= 10;
                ++count;
            }
            p[-1] = expSign;
            p -= 2;
            *p = conversion;
            if (buffer - p + precision > 509) return 0;
            if (dec.length < precision + 1) {
                i = precision + 2 - dec.length;
                while (--i) *--p = '0';
            }
            q = (char *)dec.digits + dec.length;
            i = dec.length - 1;
            while (i != 0) { *--p = *--q; --i; }
            if (precision != 0 || alternate != 0) *--p = '.';
            *--p = (unsigned char)dec.digits[0];
            if (dec.sign) *--p = '-';
            else if (sign == 1) *--p = '+';
            else if (sign == 2) *--p = ' ';
        break;
    case 'f': case 'F':
fixed_format:
            exponent = dec.exponent; fraction = dec.length - exponent - 1;
            if (fraction < 0) fraction = 0;
            if (fraction > precision) {
                func_020add04(&dec, dec.length - (fraction - precision));
                exponent = dec.exponent; fraction = dec.length - exponent - 1;
                if (fraction < 0) fraction = 0;
            }
            integer = exponent + 1;
            if (integer < 0) integer = 0;
            if (integer + fraction > 509) return 0;
            q = (char *)dec.digits + dec.length;
            count = precision - fraction;
            for (i = 0; i < count; ++i) *--p = '0';
            for (j = 0; j < fraction && j < dec.length; ++j) *--p = *--q;
            for (; j < fraction; ++j) *--p = '0';
            if (precision != 0 || alternate != 0) *--p = '.';
            if (integer) {
                for (i = 0; i < integer - dec.length; ++i) *--p = '0';
                for (; i < integer; ++i) *--p = *--q;
            } else *--p = '0';
            if (dec.sign) *--p = '-';
            else if (sign == 1) *--p = '+';
            else if (sign == 2) *--p = ' ';
        break;
    }
    result = end - func_020aaddc(p) - 1;
    func_020a7268(result, p, func_020aaddc(p));
    return result;
}
