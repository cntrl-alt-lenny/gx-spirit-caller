/* Bounded vprintf-style formatter: writes at most `len` bytes to `dst` and
 * returns the length the full text would have. */
typedef signed char s8;
typedef unsigned long long u64;
typedef struct { unsigned int len; char *cur; char *base; } DstString;

extern void string_put_char(DstString *, s8);
extern void func_02091584(DstString *, const char *, int);
/* The fill byte is plain (signed) char here: the pad argument is passed
 * sign-extended (lsl #24; asr #24), with no unsigned char mask. */
extern void func_020915e4(DstString *, char, int);
extern u64 func_020b3808(u64, u64);

typedef char *VaList;
#define VA_ARG(ap, type) (*(type *)((ap += ((sizeof(type) + 3) & ~3)) - ((sizeof(type) + 3) & ~3)))

enum {
    FLAG_BLANK = 0x1,
    FLAG_PLUS = 0x2,
    FLAG_SHARP = 0x4,
    FLAG_MINUS = 0x8,
    FLAG_ZERO = 0x10,
    FLAG_L1 = 0x20,
    FLAG_H1 = 0x40,
    FLAG_L2 = 0x80,
    FLAG_H2 = 0x100,
    FLAG_UNSIGNED = 0x1000
};

int func_02090c44(char *dst, unsigned int len, const char *fmt, VaList vlist) {
    char buf[24];
    int n_buf;
    char prefix[2];
    int n_prefix;
    const char *s = fmt;
    DstString str;

    str.len = len;
    str.base = dst;
    str.cur = dst;
    while (*s) {
        if ((unsigned int)(((unsigned char)*s ^ 0x20) - 0xa1) < 0x3c) {
            /* Shift-JIS lead byte: copy the pair */
            string_put_char(&str, *s++);
            if (*s)
                string_put_char(&str, *s++);
        } else if (*s != '%') {
            string_put_char(&str, *s++);
        } else {
            int flag = 0, width = 0, precision = -1, radix = 10;
            char hex_char = 'W'; /* 'a' - 10 */
            const char *p_start = s;
            u64 val;
            int n_pad;

            for (;;) {
                switch (*++s) {
                case '+':
                    if (s[-1] != ' ')
                        break;
                    flag |= FLAG_PLUS;
                    continue;
                case ' ':
                    flag |= FLAG_BLANK;
                    continue;
                case '-':
                    flag |= FLAG_MINUS;
                    continue;
                case '0':
                    flag |= FLAG_ZERO;
                    continue;
                }
                break;
            }
            if (*s == '*') {
                ++s, width = VA_ARG(vlist, int);
                if (width < 0)
                    width = -width, flag |= FLAG_MINUS;
            } else {
                while ((*s >= '0') && (*s <= '9'))
                    width = (width * 10) + *s++ - '0';
            }
            if (*s == '.') {
                ++s, precision = 0;
                if (*s == '*') {
                    ++s, precision = VA_ARG(vlist, int);
                    if (precision < 0)
                        precision = -1;
                } else {
                    while ((*s >= '0') && (*s <= '9'))
                        precision = (precision * 10) + *s++ - '0';
                }
            }
            switch (*s) {
            case 'h':
                if (*++s != 'h')
                    flag |= FLAG_H1;
                else
                    ++s, flag |= FLAG_H2;
                break;
            case 'l':
                if (*++s != 'l')
                    flag |= FLAG_L1;
                else
                    ++s, flag |= FLAG_L2;
                break;
            }
            switch (*s) {
            case 'o':
                radix = 8;
                flag |= FLAG_UNSIGNED;
                break;
            case 'u':
                flag |= FLAG_UNSIGNED;
                break;
            case 'X':
                hex_char = '7'; /* 'A' - 10 */
                goto put_hex;
            case 'p':
                flag |= FLAG_SHARP;
                precision = 8;
                goto put_hex;
            case 'c': {
                int c;
                if (precision >= 0)
                    goto put_invalid;
                c = VA_ARG(vlist, int);
                if (flag & FLAG_MINUS) {
                    string_put_char(&str, (char)c);
                    func_020915e4(&str, ' ', width - 1);
                } else {
                    char pad = (char)((flag & FLAG_ZERO) ? '0' : ' ');
                    func_020915e4(&str, pad, width - 1);
                    string_put_char(&str, (char)c);
                }
                ++s;
                continue;
            }
            case 's': {
                int n_str = 0;
                const char *p_str = VA_ARG(vlist, const char *);
                if (precision < 0) {
                    while (p_str[n_str])
                        ++n_str;
                } else {
                    while ((n_str < precision) && p_str[n_str])
                        ++n_str;
                }
                width -= n_str;
                if (flag & FLAG_MINUS) {
                    func_02091584(&str, p_str, n_str);
                    func_020915e4(&str, ' ', width);
                } else {
                    char pad = (char)((flag & FLAG_ZERO) ? '0' : ' ');
                    func_020915e4(&str, pad, width);
                    func_02091584(&str, p_str, n_str);
                }
                ++s;
                continue;
            }
            case 'n': {
                int pos = str.cur - str.base;
                if (flag & FLAG_H2)
                    ;
                else if (flag & FLAG_H1)
                    *VA_ARG(vlist, short *) = (short)pos;
                else if (flag & FLAG_L2)
                    *VA_ARG(vlist, u64 *) = (u64)pos;
                else
                    *VA_ARG(vlist, int *) = pos;
                ++s;
                continue;
            }
            case '%':
                if (p_start + 1 != s)
                    goto put_invalid;
                string_put_char(&str, *s++);
                continue;
            default:
            put_invalid:
                func_02091584(&str, p_start, s - p_start);
                continue;
            case 'x':
            put_hex:
                radix = 16;
                flag |= FLAG_UNSIGNED;
                break;
            case 'd':
            case 'i':
                break;
            }

            n_prefix = 0;
            if (flag & FLAG_MINUS)
                flag &= ~FLAG_ZERO;
            if (precision >= 0)
                flag &= ~FLAG_ZERO;
            else
                precision = 1;
            if (flag & FLAG_UNSIGNED) {
                if (flag & FLAG_H2)
                    val = VA_ARG(vlist, unsigned char);
                else if (flag & FLAG_H1)
                    val = VA_ARG(vlist, unsigned short);
                else if (flag & FLAG_L2)
                    val = VA_ARG(vlist, u64);
                else
                    val = VA_ARG(vlist, unsigned int);
                flag &= ~(FLAG_PLUS | FLAG_BLANK);
                if (flag & FLAG_SHARP) {
                    if (radix == 16) {
                        if (val != 0) {
                            prefix[0] = (char)(hex_char + 0x21); /* 'x' or 'X' */
                            prefix[1] = '0';
                            n_prefix = 2;
                        }
                    } else if (radix == 8) {
                        prefix[0] = '0';
                        n_prefix = 1;
                    }
                }
            } else {
                if (flag & FLAG_H2)
                    val = VA_ARG(vlist, signed char);
                else if (flag & FLAG_H1)
                    val = VA_ARG(vlist, short);
                else if (flag & FLAG_L2)
                    val = VA_ARG(vlist, u64);
                else
                    val = VA_ARG(vlist, int);
                if ((val >> 32) & 0x80000000) {
                    val = ~val + 1;
                    prefix[0] = '-';
                    n_prefix = 1;
                } else if (val != 0 || precision != 0) {
                    if (flag & FLAG_PLUS) {
                        prefix[0] = '+';
                        n_prefix = 1;
                    } else if (flag & FLAG_BLANK) {
                        prefix[0] = ' ';
                        n_prefix = 1;
                    }
                }
            }
            n_buf = 0;
            switch (radix) {
            case 8:
                while (val != 0) {
                    int d = (int)(val & 0x07);
                    val >>= 3;
                    buf[n_buf++] = (char)(d + '0');
                }
                break;
            case 10:
                if ((val >> 32) == 0) {
                    unsigned int v = (unsigned int)val;
                    while (v) {
                        unsigned int r = v / 10;
                        int d = (int)(v - r * 10);
                        v = r;
                        buf[n_buf++] = (char)(d + '0');
                    }
                } else {
                    while (val) {
                        u64 r = func_020b3808(val, 10);
                        int d = (int)(val - r * 10);
                        val = r;
                        buf[n_buf++] = (char)(d + '0');
                    }
                }
                break;
            case 16:
                while (val != 0) {
                    int d = (int)(val & 0x0f);
                    val >>= 4;
                    buf[n_buf++] = (char)((d < 10) ? (d + '0') : (d + hex_char));
                }
                break;
            }
            if (n_prefix > 0 && prefix[0] == '0') {
                n_prefix = 0;
                buf[n_buf++] = '0';
            }

            n_pad = precision - n_buf;
            if (flag & FLAG_ZERO) {
                if (n_pad < width - n_buf - n_prefix)
                    n_pad = width - n_buf - n_prefix;
            }
            if (n_pad > 0)
                width -= n_pad;
            width -= n_prefix + n_buf;
            if (!(flag & FLAG_MINUS))
                func_020915e4(&str, ' ', width);
            while (n_prefix > 0)
                string_put_char(&str, prefix[--n_prefix]);
            func_020915e4(&str, '0', n_pad);
            while (n_buf > 0)
                string_put_char(&str, buf[--n_buf]);
            if (flag & FLAG_MINUS)
                func_020915e4(&str, ' ', width);
            ++s;
        }
    }
    if (str.len > 0)
        *str.cur = '\0';
    else if (len > 0)
        *(str.base + len - 1) = '\0';
    return str.cur - str.base;
}
