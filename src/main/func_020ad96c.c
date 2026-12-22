typedef struct { unsigned char mode, sign, a, alternate, b; unsigned short conversion; int width, precision; } Format;
typedef struct { signed char sign; short exponent; unsigned char length; unsigned char digits[33]; } Decimal;
typedef struct { unsigned char style; short digits; } DecimalFormat;
extern void func_020b10e0(Decimal *fmt, double value, Decimal *p);
extern double func_020b005c(double value);
extern unsigned short *func_020aee58(unsigned short *dst, const unsigned short *src);
extern unsigned short *func_020ad438(int, unsigned short *, Format);
extern const unsigned short data_02102aa4[], data_02102ab0[], data_02102abc[], data_02102ac8[], data_02102ad0[], data_02102ad8[], data_02102ae4[], data_02102af0[], data_02102af8[];
unsigned short *func_020ad96c(double value, unsigned short *end, Format fmt) {
    DecimalFormat df;
    Format expfmt;
    Decimal dec;
    unsigned short *out = end;
    double input = value;
    int i;
    signed char *bytes;
    unsigned int exponent;
    unsigned char *mantissa;
    int remaining, bit;
    unsigned char digit;
    if (fmt.precision > 509) return 0;
    df.style = 0;
    df.digits = 32;
    func_020b10e0((Decimal *)&df, input, &dec);
    if (0.0 == func_020b005c(value)) {
        out = end - 6;
        func_020aee58(out, data_02102aa4);
        return out;
    }
    if (dec.digits[0] == 'I') {
        if (dec.sign) {
            out = end - 5;
            if (fmt.conversion == 'A') func_020aee58(out, data_02102ab0);
            else func_020aee58(out, data_02102abc);
        } else {
            out = end - 4;
            if (fmt.conversion == 'A') func_020aee58(out, data_02102ac8);
            else func_020aee58(out, data_02102ad0);
        }
        return out;
    }
    if (dec.digits[0] == 'N') {
        if (dec.sign) {
            out = end - 5;
            if (fmt.conversion == 'A') func_020aee58(out, data_02102ad8);
            else func_020aee58(out, data_02102ae4);
        } else {
            out = end - 4;
            if (fmt.conversion == 'A') func_020aee58(out, data_02102af0);
            else func_020aee58(out, data_02102af8);
        }
        return out;
    }
    expfmt.mode = 1;
    expfmt.sign = 1;
    expfmt.a = 0;
    expfmt.alternate = 0;
    expfmt.b = 0;
    expfmt.width = 0;
    expfmt.precision = 1;
    expfmt.conversion = 'd';
    bytes = (signed char *)&value;
    for (i = 0; i < 4; i++) {
        signed char tmp = bytes[i];
        bytes[i] = bytes[7-i];
        bytes[7-i] = tmp;
    }
    exponent = ((unsigned char *)&value)[0];
    exponent <<= 25;
    exponent |= (unsigned int)((unsigned char *)&value)[1] << 17;
    exponent = (exponent >> 21) & 0x7ff;
    out = func_020ad438((int)exponent - 1023, end, expfmt);
    if (fmt.conversion == 'a') *--out = 'p';
    else *--out = 'P';
    bit = fmt.precision * 4 + 11;
    mantissa = (unsigned char *)&value;
    for (remaining = fmt.precision; remaining >= 1; remaining--, bit -= 4) {
        if (bit < 64) {
            int shift = 7 - (bit & 7);
            digit = mantissa[bit >> 3] >> shift;
            if ((bit & ~7) != ((bit - 4) & ~7)) {
                digit |= mantissa[(bit >> 3)-1] << 8 >> shift;
            }
            digit &= 15;
            if (digit < 10) digit += '0';
            else if (fmt.conversion == 'a') digit += 0x57;
            else digit += 0x37;
        } else digit = '0';
        *--out = digit;
    }
    if (fmt.precision != 0 || fmt.alternate != 0) *--out = '.';
    *--out = '1';
    if (fmt.conversion == 'a') *--out = 'x';
    else *--out = 'X';
    *--out = '0';
    if (dec.sign) *--out = '-';
    else if (fmt.sign == 1) *--out = '+';
    else if (fmt.sign == 2) *--out = ' ';
    return out;
}
