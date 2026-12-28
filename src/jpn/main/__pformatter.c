/* __pformatter: the C library's printf engine. A conversion that cannot be formatted jumps to the
 * default case, which writes the rest of the format string as it stands and ends. The original has
 * one copy of that block, hence the gotos. */
#include <runtime/string_size.h>

#include "game/base_ten.h"

#define ARG(type) (ap += sizeof(type), *(type *)(ap - sizeof(type)))

typedef unsigned char u8;

/* PrintfFormat.length, from parse_format. */
enum {
    LENGTH_NONE, LENGTH_HH, LENGTH_H, LENGTH_L, LENGTH_LL,
    LENGTH_WIDE,                    /* %ls and %lc */
    LENGTH_J, LENGTH_Z, LENGTH_T, LENGTH_LONG_DOUBLE
};

#define BUFFER_SIZE 512
#define PAD_WITH_ZEROS 2            /* .justify; 0: spaces after the text, 1: before it */
#define BAD_CONVERSION 255          /* parse_format found an error */

extern unsigned short gEmptyWideText[]; /* L"" */
extern char gPrintfNullText[]; /* "" */
extern int Runtime_GetStringLength(const char *);
extern char *parse_format(char *format, char **args, PrintfFormat *out);
extern char *long2str(unsigned long value, char *end, PrintfFormat format);
extern char *longlong2str(unsigned long long value, char *end, PrintfFormat format);
extern char *float2str(double value, char *end, PrintfFormat format);
extern char *double2hex(double value, char *end, PrintfFormat format);
extern unsigned int wcstombs(char *dst, const unsigned short *src, unsigned int size);
extern void *memchr(const void *data, int value, int size);

int __pformatter(int (*write)(void *, const char *, int), void *context, char *fmt, char *ap) {
    char buffer[BUFFER_SIZE];
    PrintfFormat f;
    char padding = ' ';
    char space;
    long long wide;
    char *percent;
    int count;
    int errorCount;
    int literalCount;
    long value;
    int size;
    char *text;
    int total = 0;
    double real;

    while (*fmt) {
        percent = Strchr(fmt, '%');
        if (!percent) {
            literalCount = Runtime_GetStringLength(fmt);
            total += literalCount;
            if (literalCount && !write(context, fmt, literalCount)) {
                return -1;
            }
            break;
        }
        literalCount = percent - fmt;
        total += literalCount;
        if (literalCount && !write(context, fmt, literalCount)) {
            return -1;
        }
        fmt = parse_format(percent, &ap, &f);
        switch (f.conversion) {
        case 'd':
        case 'i':
            if (f.length == LENGTH_L) {
                value = ARG(long);
            } else if (f.length == LENGTH_LL) {
                wide = ARG(long long);
            } else if (f.length == LENGTH_J) {
                wide = ARG(long long);
            } else if (f.length == LENGTH_Z) {
                value = ARG(long);
            } else if (f.length == LENGTH_T) {
                value = ARG(long);
            } else {
                value = ARG(int);
            }
            if (f.length == LENGTH_H) {
                value = (short)value;
            }
            if (f.length == LENGTH_HH) {
                value = (signed char)value;
            }
            if (f.length == LENGTH_LL || f.length == LENGTH_J) {
                text = longlong2str(wide, buffer + BUFFER_SIZE, f);
                if (text) {
                    /* formatted */
                } else {
                    goto print_rest;
                }
            } else {
                text = long2str(value, buffer + BUFFER_SIZE, f);
                if (!text) {
                    goto print_rest;
                }
            }
            size = buffer + BUFFER_SIZE - 1 - text;
            break;
        case 'o':
        case 'u':
        case 'x':
        case 'X':
            if (f.length == LENGTH_L) {
                value = ARG(unsigned long);
            } else if (f.length == LENGTH_LL) {
                wide = ARG(unsigned long long);
            } else if (f.length == LENGTH_J) {
                wide = ARG(unsigned long long);
            } else if (f.length == LENGTH_Z) {
                value = ARG(unsigned long);
            } else if (f.length == LENGTH_T) {
                value = ARG(unsigned long);
            } else {
                value = ARG(unsigned int);
            }
            if (f.length == LENGTH_H) {
                value = (unsigned short)value;
            }
            if (f.length == LENGTH_HH) {
                value = (unsigned char)value;
            }
            if (f.length == LENGTH_LL || f.length == LENGTH_J) {
                text = longlong2str(wide, buffer + BUFFER_SIZE, f);
                if (text) {
                    /* formatted */
                } else {
                    goto print_rest;
                }
            } else {
                text = long2str(value, buffer + BUFFER_SIZE, f);
                if (!text) {
                    goto print_rest;
                }
            }
            size = buffer + BUFFER_SIZE - 1 - text;
            break;
        case 'e':
        case 'E':
        case 'f':
        case 'F':
        case 'g':
        case 'G':
            if (f.length == LENGTH_LONG_DOUBLE) {
                real = ARG(long double);
            } else {
                real = ARG(double);
            }
            text = float2str(real, buffer + BUFFER_SIZE, f);
            if (!text) {
                goto print_rest;
            }
            size = buffer + BUFFER_SIZE - 1 - text;
            break;
        case 'a':
        case 'A':
            if (f.length == LENGTH_LONG_DOUBLE) {
                real = ARG(long double);
            } else {
                real = ARG(double);
            }
            text = double2hex(real, buffer + BUFFER_SIZE, f);
            if (!text) {
                goto print_rest;
            }
            size = buffer + BUFFER_SIZE - 1 - text;
            break;
        case 's':
            if (f.length == LENGTH_WIDE) {
                const unsigned short *s = ARG(const unsigned short *);

                if ((int)wcstombs(buffer, s ? s : gEmptyWideText, BUFFER_SIZE) < 0) {
                    goto print_rest;
                }
                text = buffer;
            } else {
                text = ARG(char *);
            }
            if (!text) {
                text = gPrintfNullText;
            }
            if (f.alternate) {      /* %#s: the first byte is the length */
                size = (unsigned char)*text++;
                if (f.hasPrecision && size > f.precision) {
                    size = f.precision;
                }
            } else if (f.hasPrecision) {
                char *end;

                size = f.precision;
                end = memchr(text, 0, size);
                if (end) {
                    size = end - text;
                }
            } else {
                size = Runtime_GetStringLength(text);
            }
            break;
        case 'n': {
            void *p = ARG(void *);

            switch (f.length) {
            case LENGTH_NONE:
                *(int *)p = total;
                break;
            case LENGTH_H:
                *(short *)p = total;
                break;
            case LENGTH_L:
                *(long *)p = total;
                break;
            case LENGTH_J:
                *(long long *)p = total;
                break;
            case LENGTH_Z:
                *(long *)p = total;
                break;
            case LENGTH_T:
                *(long *)p = total;
                break;
            case LENGTH_LL:
                *(long long *)p = total;
                break;
            }
            continue;
        }
        case 'c':
            buffer[0] = ARG(int);
            text = buffer;
            size = 1;
            break;
        case '%':
            buffer[0] = '%';
            text = buffer;
            size = 1;
            break;
        case BAD_CONVERSION:
        default:
        print_rest:
            errorCount = Runtime_GetStringLength(percent);
            if (errorCount && !write(context, percent, errorCount)) {
                return -1;
            }
            return total + errorCount;
        }
        count = size;
        if (f.justify) {
            padding = f.justify == PAD_WITH_ZEROS ? '0' : ' ';
            if ((*text == '+' || *text == '-' || *text == ' ') && padding == '0') {
                if (!write(context, text, 1)) {
                    return -1;
                }
                ++ text;
                --size;
            }
            while (count < f.width) {
                if (!write(context, &padding, 1)) {
                    return -1;
                }
                ++ count;
            }
        }
        if (size && !write(context, text, size)) {
            return -1;
        }
        if (!f.justify) {
            while (count < f.width) {
                space = ' ';
                if (!write(context, &space, 1)) {
                    return -1;
                }
                ++ count;
            }
        }
        total += count;
    }
    return total;
}
