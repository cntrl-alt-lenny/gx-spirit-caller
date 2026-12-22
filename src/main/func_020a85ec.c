/* Formats a double as decimal text backwards from the end of a buffer
 * (%e, %f and %g conversions); returns the first character, or 0 when the
 * result would not fit the conversion buffer. */
typedef struct { unsigned char justify, sign, precision, alternate, length, conversion; int width, digits; } Format;
typedef struct { signed char sign; short exponent; struct { unsigned char length; unsigned char text[32]; unsigned char pad; } sig; } Decimal;
typedef struct { char style; short digits; } DecForm;
typedef struct { char s[5]; } S5;
typedef struct { char s[4]; } S4;

extern const unsigned short data_020c3754[];
extern S5 data_02102a68, data_02102a70, data_02102a80, data_02102a88;
extern S4 data_02102a78, data_02102a7c, data_02102a90, data_02102a94;
extern void func_020a84c8(Decimal *, int);
extern void func_020b10e0(const DecForm *form, double value, Decimal *d);

static inline int isUpper(int c)
{
    return c < 0 || c >= 128 ? 0 : data_020c3754[c] & 0x200;
}

typedef struct { unsigned char s[2]; } S2;

static inline void copy5(char *dst, const S5 *src)
{
    const unsigned char *in = (const unsigned char *)src;
    ((S2 *)dst)[0] = ((const S2 *)in)[0];
    ((S2 *)dst)[1] = ((const S2 *)in)[1];
    dst[4] = in[4];
}

static inline void copy4(char *dst, const S4 *src)
{
    const S2 *in = (const S2 *)src;
    S2 *out = (S2 *)dst;
    *out++ = *in++;
    *out = *in;
}

char *func_020a85ec(double value, char *end, Format format)
{
    Decimal d;
    DecForm form;
    char *q;
    char *p;
    int n, count, sign;
    int integer, fraction;

    if (format.digits > 509)
        return 0;

    form.style = 0;
    form.digits = 32;
    func_020b10e0(&form, value, &d);

    q = (char *)d.sig.text + d.sig.length;
    while (d.sig.length > 1 && *--q == '0') {
        --d.sig.length;
        ++d.exponent;
    }

    switch (*d.sig.text) {
    case '0':
        d.exponent = 0;
        break;
    case 'I':
        if (value < 0) {
            p = end - 5;
            if (isUpper(format.conversion))
                copy5(p, &data_02102a68);
            else
                copy5(p, &data_02102a70);
        } else {
            p = end - 4;
            if (isUpper(format.conversion))
                copy4(p, &data_02102a78);
            else
                copy4(p, &data_02102a7c);
        }
        return p;
    case 'N':
        if (d.sign) {
            p = end - 5;
            if (isUpper(format.conversion))
                copy5(p, &data_02102a80);
            else
                copy5(p, &data_02102a88);
        } else {
            p = end - 4;
            if (isUpper(format.conversion))
                copy4(p, &data_02102a90);
            else
                copy4(p, &data_02102a94);
        }
        return p;
    }

    d.exponent += d.sig.length - 1;
    p = end;
    *--p = 0;

    switch (format.conversion) {
    case 'g':
    case 'G':
        if (d.sig.length > format.digits)
            func_020a84c8(&d, format.digits);
        if (d.exponent < -4 || d.exponent >= format.digits) {
            if (format.alternate)
                --format.digits;
            else
                format.digits = d.sig.length - 1;
            if (format.conversion == 'g')
                format.conversion = 'e';
            else
                format.conversion = 'E';
            goto e_format;
        }
        if (format.alternate)
            format.digits -= d.exponent + 1;
        else if ((format.digits = d.sig.length - (d.exponent + 1)) < 0)
            format.digits = 0;
        goto f_format;

    case 'e':
    case 'E':
    e_format:
        if (d.sig.length > format.digits + 1)
            func_020a84c8(&d, format.digits + 1);
        n = d.exponent;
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
        if (end - p + format.digits > 509)
            return 0;
        if (d.sig.length < format.digits + 1)
            for (n = format.digits + 1 - d.sig.length + 1; --n;)
                *--p = '0';
        for (n = d.sig.length, q = (char *)d.sig.text + d.sig.length; --n;)
            *--p = *--q;
        if (format.digits || format.alternate)
            *--p = '.';
        *--p = *d.sig.text;
        if (d.sign)
            *--p = '-';
        else if (format.sign == 1)
            *--p = '+';
        else if (format.sign == 2)
            *--p = ' ';
        break;

    case 'f':
    case 'F':
    f_format:
        if ((fraction = d.sig.length - d.exponent - 1) < 0)
            fraction = 0;
        if (fraction > format.digits) {
            func_020a84c8(&d, d.sig.length - (fraction - format.digits));
            if ((fraction = d.sig.length - d.exponent - 1) < 0)
                fraction = 0;
        }
        if ((integer = d.exponent + 1) < 0)
            integer = 0;
        if (integer + fraction > 509)
            return 0;
        q = (char *)d.sig.text + d.sig.length;
        for (count = 0; count < format.digits - fraction; ++count)
            *--p = '0';
        for (count = 0; count < fraction && count < d.sig.length; ++count)
            *--p = *--q;
        for (; count < fraction; ++count)
            *--p = '0';
        if (format.digits || format.alternate)
            *--p = '.';
        if (integer) {
            for (count = 0; count < integer - d.sig.length; ++count)
                *--p = '0';
            for (; count < integer; ++count)
                *--p = *--q;
        } else
            *--p = '0';
        if (d.sign)
            *--p = '-';
        else if (format.sign == 1)
            *--p = '+';
        else if (format.sign == 2)
            *--p = ' ';
        break;
    }
    return p;
}
