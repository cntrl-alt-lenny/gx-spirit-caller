typedef struct { unsigned char mode, sign, a, alternate, b; unsigned short conversion; int width, precision; } Format;
typedef struct { signed char sign; short exponent; unsigned char length; unsigned char digits[33]; } Decimal;
typedef struct { unsigned char style; short digits; } DecimalFormat;
extern void func_020b0fec(Decimal *fmt, double value, Decimal *p);
extern double func_020aff68(double value);
extern unsigned short *func_020aed64(unsigned short *dst, const unsigned short *src);
extern unsigned short *func_020ad344(int, unsigned short *, Format);
extern const unsigned short data_021029c4[], data_021029d0[], data_021029dc[], data_021029e8[], data_021029f0[], data_021029f8[], data_02102a04[], data_02102a10[], data_02102a18[];
unsigned short *func_020ad878(double value, unsigned short *end, Format fmt) {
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
    func_020b0fec((Decimal *)&df, input, &dec);
    if (0.0 == func_020aff68(value)) {
        out = end - 6;
        func_020aed64(out, data_021029c4);
        return out;
    }
    if (dec.digits[0] == 'I') {
        if (dec.sign) {
            out = end - 5;
            if (fmt.conversion == 'A') func_020aed64(out, data_021029d0);
            else func_020aed64(out, data_021029dc);
        } else {
            out = end - 4;
            if (fmt.conversion == 'A') func_020aed64(out, data_021029e8);
            else func_020aed64(out, data_021029f0);
        }
        return out;
    }
    if (dec.digits[0] == 'N') {
        if (dec.sign) {
            out = end - 5;
            if (fmt.conversion == 'A') func_020aed64(out, data_021029f8);
            else func_020aed64(out, data_02102a04);
        } else {
            out = end - 4;
            if (fmt.conversion == 'A') func_020aed64(out, data_02102a10);
            else func_020aed64(out, data_02102a18);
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
    out = func_020ad344((int)exponent - 1023, end, expfmt);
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
