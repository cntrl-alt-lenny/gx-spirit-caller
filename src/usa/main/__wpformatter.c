#include "game/wide_print_buffer.h"

#include "game/base_ten.h"

typedef unsigned short u16;
typedef unsigned char u8;

extern u16 gWideEmptyString[];
extern const u16 *parse_format__wide(const u16 *, int **args, WidePrintfFormat *out);
extern u16 *wcschr(u16 *str, u16 needle);
extern int wcslen(const u16 *);
extern int Runtime_GetStringLength(const char *);
extern void *memchr(const void *data, int value, int size);
extern u16 *FindU16InArray(u16 *arr, u16 val, int count);
extern unsigned int mbstowcs(u16 *dst, const char *src, unsigned int size);
extern int mbtowc(u16 *dst, const char *src, unsigned int length);
extern u16 *long2str__wide(unsigned int value, u16 *end, WidePrintfFormat fmt);
extern u16 *longlong2str__wide(unsigned long long value, u16 *end, WidePrintfFormat format);
extern u16 *float2str__wide(double value, u16 *end, WidePrintfFormat format);
extern u16 *double2hex__wide(double value, u16 *end, WidePrintfFormat format);
extern u16 gWideFormatNullString[];

int __wpformatter(unsigned short *(*write)(WidePrintBuffer *, const u16 *, unsigned int),
    WidePrintBuffer *ctx, const u16 *fmt, int *args) {
    int total = 0;
    int len;
    u16 *text;
    u16 buf[512];
    WidePrintfFormat f;
    u16 pad = ' ';
    u16 space;
    char ch;
    long long wide;
    long value;
    const u16 *percent;
    int prefix;
    const char *bytes;
    double real;
    while (*fmt) {
        percent = wcschr((u16 *)fmt, '%');
        if (percent == 0) {
            prefix = wcslen(fmt);
            total += prefix;
            if (!prefix) {
                break;
            }
            if (!write(ctx, fmt, prefix)) {
                return -1;
            }
            break;
        }
        prefix = percent - fmt;
        total += prefix;
        if (prefix && !write(ctx, fmt, prefix)) {
            return -1;
        }
        fmt = parse_format__wide(percent, &args, &f);
        switch (f.conversion) {
        case 'd':
        case 'i':
            if (f.length == 3) {
                args++;
                value = ((long *)args)[-1];
            } else if (f.length == 4) {
                args += 2;
                wide = *(long long *)(args - 2);
            } else if (f.length == 6) {
                args += 2;
                wide = *(long long *)(args - 2);
            } else if (f.length == 7) {
                args++;
                value = ((unsigned long *)args)[-1];
            } else if (f.length == 8) {
                args++;
                value = ((long *)args)[-1];
            } else {
                args++;
                value = args[-1];
            }
            if (f.length == 2) {
                value = (short)value;
            }
            if (f.length == 4 || f.length == 6) {
                text = longlong2str__wide(wide, buf + 512, f);
                if (text != 0) {
                    len = buf + 511 - text;
                } else {
                    goto print_rest;
                }
            } else {
                text = long2str__wide(value, buf + 512, f);
                if (text != 0) {
                    len = buf + 511 - text;
                } else {
                    goto print_rest;
                }
            }
            len = buf + 511 - text;
            break;
        case 'o':
        case 'u':
        case 'x':
        case 'X':
            if (f.length == 3) {
                args++;
                value = ((long *)args)[-1];
            } else if (f.length == 4) {
                args += 2;
                wide = *(long long *)(args - 2);
            } else if (f.length == 6) {
                args += 2;
                wide = *(long long *)(args - 2);
            } else if (f.length == 7) {
                args++;
                value = ((unsigned long *)args)[-1];
            } else if (f.length == 8) {
                args++;
                value = ((long *)args)[-1];
            } else {
                args++;
                value = args[-1];
            }
            if (f.length == 2) {
                value = (u16)value;
            }
            if (f.length == 4 || f.length == 6) {
                text = longlong2str__wide(wide, buf + 512, f);
                if (text != 0) {
                    len = buf + 511 - text;
                } else {
                    goto print_rest;
                }
            } else {
                text = long2str__wide(value, buf + 512, f);
                if (text != 0) {
                    len = buf + 511 - text;
                } else {
                    goto print_rest;
                }
            }
            len = buf + 511 - text;
            break;
        case 'f':
        case 'F':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
            if (f.length == 9) {
                args += 2;
                real = *(long double *)(args - 2);
            } else {
                args += 2;
                real = *(double *)(args - 2);
            }
            text = float2str__wide(real, buf + 512, f);
            if (!text) {
                goto print_rest;
            }
            len = buf + 511 - text;
            break;
        case 'a':
        case 'A':
            if (f.length == 9) {
                args += 2;
                real = *(long double *)(args - 2);
            } else {
                args += 2;
                real = *(double *)(args - 2);
            }
            text = double2hex__wide(real, buf + 512, f);
            if (!text) {
                goto print_rest;
            }
            len = buf + 511 - text;
            break;
        case 's':
            if (f.length == 5) {
                args++;
                text = (u16 *)args[-1];
                if (!text) {
                    text = gWideEmptyString;
                }
                if (f.alternate) {
                    len = *text++ & 0xff;
                    if (f.hasPrecision && len > f.precision) {
                        len = f.precision;
                    }
                } else if (f.hasPrecision) {
                    u16 *end;

                    len = f.precision;
                    end = FindU16InArray(text, 0, len);
                    if (end) {
                        len = end - text;
                    }
                } else {
                    len = wcslen(text);
                }
            } else {
                int count;

                args++;
                bytes = (char *)args[-1];
                if (!bytes) {
                    bytes = (char *)(gWideFormatNullString);
                }
                if (f.alternate) {
                    /* Original library bug, kept: this reads the length from
                     * `text`, but only `bytes` was set for this argument. */
                    count = *text & 0xff;
                    if (f.hasPrecision && count > f.precision) {
                        count = f.precision;
                    }
                } else if (f.hasPrecision) {
                    char *end;

                    count = f.precision;
                    end = memchr(bytes, 0, count);
                    if (end) {
                        count = end - bytes;
                    }
                } else {
                    count = Runtime_GetStringLength(bytes);
                }
                len = mbstowcs(buf, bytes, count);
                if (len < 0) {
                    goto print_rest;
                }
                text = buf;
            }
            break;
        case 'n':
            args++;
            text = (u16 *)args[-1];
            switch (f.length) {
            case 0:
                *(int *)text = total;
                break;
            case 2:
                *(short *)text = total;
                break;
            case 3:
                *(long *)text = total;
                break;
            case 6:
                *(long long *)text = total;
                break;
            case 7:
                *(unsigned int *)text = total;
                break;
            case 8:
                *(int *)text = total;
                break;
            case 4:
                *(long long *)text = total;
                break;
            }
            continue;
        case 'c':
            text = buf;
            if (f.length == 5) {
                len = 1;
                args++;
                *text = args[-1];
            } else {
                args++;
                ch = args[-1];
                len = mbtowc(text, &ch, 1);
            }
            break;
        case '%':
            buf[0] = '%';
            text = buf;
            len = 1;
            break;
        case 0xffff:
        default:
        print_rest:
            len = wcslen(percent);
            if (len && !write(ctx, percent, len)) {
                return -1;
            }
            return total + len;
        }
        int n = len;

        if (f.justify) {
            int padding = f.justify == 2 ? '0' : ' ';

            pad = padding;
            if ((*text == '+' || *text == '-' || *text == ' ') && padding == '0') {
                if (!write(ctx, text, 1)) {
                    return -1;
                }
                ++ text;
                --len;
            }
            while (n < f.width) {
                if (!write(ctx, &pad, 1)) {
                    return -1;
                }
                ++ n;
            }
        }
        if (len && !write(ctx, text, len)) {
            return -1;
        }
        if (!f.justify) {
            while (n < f.width) {
                space = ' ';
                if (!write(ctx, &space, 1)) {
                    return -1;
                }
                ++ n;
            }
        }
        total += n;
    }
    return total;
}
