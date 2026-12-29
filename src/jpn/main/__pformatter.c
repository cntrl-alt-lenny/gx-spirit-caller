/* __pformatter: the C library's printf engine. A conversion that cannot be formatted jumps to the
 * default case, which writes the rest of the format string as it stands and ends. The original has
 * one copy of that block, hence the gotos. */
#include "../game/buddy_service.h"
#include "../game/runtime_string.h"
#include "../game/format_text.h"
#include <runtime/string_size.h>

#include "../game/base_ten.h"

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

extern char *long2str(unsigned long value, char *end, PrintfFormat format);
extern char *longlong2str(unsigned long long value, char *end, PrintfFormat format);
extern void *memchr(const void *data, int value, int size);

int __pformatter(int (*write)(void *, const char *, int), void *context, char *formatText,
    char *ap) {
    char buffer[BUFFER_SIZE];
    PrintfFormat spec;
    char padding = ' ';
    char space;
    long long wideValue;
    char *percent;
    int count;
    int errorCount;
    int literalCount;
    long value;
    int size;
    char *text;
    int total = 0;
    double real;

    while (*formatText) {
        percent = Strchr(formatText, '%');
        if (!percent) {
            literalCount = Runtime_GetStringLength(formatText);
            total += literalCount;
            if (literalCount && !write(context, formatText, literalCount)) {
                return -1;
            }
            break;
        }
        literalCount = percent - formatText;
        total += literalCount;
        if (literalCount && !write(context, formatText, literalCount)) {
            return -1;
        }
        formatText = parse_format(percent, &ap, &spec);
        switch (spec.conversion) {
        case 'd':
        case 'i':
            if (spec.length == LENGTH_L) {
                value = ARG(long);
            } else if (spec.length == LENGTH_LL) {
                wideValue = ARG(long long);
            } else if (spec.length == LENGTH_J) {
                wideValue = ARG(long long);
            } else if (spec.length == LENGTH_Z) {
                value = ARG(long);
            } else if (spec.length == LENGTH_T) {
                value = ARG(long);
            } else {
                value = ARG(int);
            }
            if (spec.length == LENGTH_H) {
                value = (short)value;
            }
            if (spec.length == LENGTH_HH) {
                value = (signed char)value;
            }
            if (spec.length == LENGTH_LL || spec.length == LENGTH_J) {
                text = longlong2str(wideValue, buffer + BUFFER_SIZE, spec);
                if (text) {
                    /* Keep the success branch first for the original branch order. */
                } else {
                    goto writeRemainingFormat;
                }
            } else {
                text = long2str(value, buffer + BUFFER_SIZE, spec);
                if (!text) {
                    goto writeRemainingFormat;
                }
            }
            size = buffer + BUFFER_SIZE - 1 - text;
            break;
        case 'o':
        case 'u':
        case 'x':
        case 'X':
            if (spec.length == LENGTH_L) {
                value = ARG(unsigned long);
            } else if (spec.length == LENGTH_LL) {
                wideValue = ARG(unsigned long long);
            } else if (spec.length == LENGTH_J) {
                wideValue = ARG(unsigned long long);
            } else if (spec.length == LENGTH_Z) {
                value = ARG(unsigned long);
            } else if (spec.length == LENGTH_T) {
                value = ARG(unsigned long);
            } else {
                value = ARG(unsigned int);
            }
            if (spec.length == LENGTH_H) {
                value = (unsigned short)value;
            }
            if (spec.length == LENGTH_HH) {
                value = (unsigned char)value;
            }
            if (spec.length == LENGTH_LL || spec.length == LENGTH_J) {
                text = longlong2str(wideValue, buffer + BUFFER_SIZE, spec);
                if (text) {
                    /* Keep the success branch first for the original branch order. */
                } else {
                    goto writeRemainingFormat;
                }
            } else {
                text = long2str(value, buffer + BUFFER_SIZE, spec);
                if (!text) {
                    goto writeRemainingFormat;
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
            if (spec.length == LENGTH_LONG_DOUBLE) {
                real = ARG(long double);
            } else {
                real = ARG(double);
            }
            text = float2str(real, buffer + BUFFER_SIZE, spec);
            if (!text) {
                goto writeRemainingFormat;
            }
            size = buffer + BUFFER_SIZE - 1 - text;
            break;
        case 'a':
        case 'A':
            if (spec.length == LENGTH_LONG_DOUBLE) {
                real = ARG(long double);
            } else {
                real = ARG(double);
            }
            text = double2hex(real, buffer + BUFFER_SIZE, spec);
            if (!text) {
                goto writeRemainingFormat;
            }
            size = buffer + BUFFER_SIZE - 1 - text;
            break;
        case 's':
            if (spec.length == LENGTH_WIDE) {
                const unsigned short *s = ARG(const unsigned short *);

                if ((int)wcstombs(buffer, s ? s : gEmptyWideText, BUFFER_SIZE) < 0) {
                    goto writeRemainingFormat;
                }
                text = buffer;
            } else {
                text = ARG(char *);
            }
            if (!text) {
                text = gPrintfNullText;
            }
            if (spec.alternate) {      /* %#s: the first byte is the length */
                size = (unsigned char)*text++;
                if (spec.hasPrecision && size > spec.precision) {
                    size = spec.precision;
                }
            } else if (spec.hasPrecision) {
                char *end;

                size = spec.precision;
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

            switch (spec.length) {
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
        writeRemainingFormat:
            errorCount = Runtime_GetStringLength(percent);
            if (errorCount && !write(context, percent, errorCount)) {
                return -1;
            }
            return total + errorCount;
        }
        count = size;
        if (spec.justify) {
            padding = spec.justify == PAD_WITH_ZEROS ? '0' : ' ';
            if ((*text == '+' || *text == '-' || *text == ' ') && padding == '0') {
                if (!write(context, text, 1)) {
                    return -1;
                }
                ++ text;
                --size;
            }
            while (count < spec.width) {
                if (!write(context, &padding, 1)) {
                    return -1;
                }
                ++ count;
            }
        }
        if (size && !write(context, text, size)) {
            return -1;
        }
        if (!spec.justify) {
            while (count < spec.width) {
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
