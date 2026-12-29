#include "../game/buddy_service.h"
#include "../game/runtime_string.h"
#include "../game/format_text.h"
#include "game/wide_print_buffer.h"

#include "../game/base_ten.h"

typedef unsigned short u16;
typedef unsigned char u8;

extern void *memchr(const void *data, int value, int size);
extern u16 *FindU16InArray(u16 *arr, u16 val, int count);
extern u16 *longlong2str__wide(unsigned long long value, u16 *end, WidePrintfFormat format);

int __wpformatter(unsigned short *(*write)(WidePrintBuffer *, const u16 *, unsigned int),
    WidePrintBuffer *ctx, const u16 *formatText, int *args) {
    enum {
        LENGTH_NONE, LENGTH_HH, LENGTH_H, LENGTH_L, LENGTH_LL,
        LENGTH_WIDE, LENGTH_J, LENGTH_Z, LENGTH_T, LENGTH_LONG_DOUBLE
    };
    enum { BUFFER_SIZE = 512, PAD_WITH_ZEROS = 2 };

    int total = 0;
    int length;
    u16 *text;
    u16 buffer[BUFFER_SIZE];
    WidePrintfFormat spec;
    u16 pad = ' ';
    u16 space;
    char ch;
    long long wideValue;
    long value;
    const u16 *percent;
    int prefix;
    const char *bytes;
    double real;
    while (*formatText) {
        percent = wcschr((u16 *)formatText, '%');
        if (percent == 0) {
            prefix = wcslen(formatText);
            total += prefix;
            if (!prefix) {
                break;
            }
            if (!write(ctx, formatText, prefix)) {
                return -1;
            }
            break;
        }
        prefix = percent - formatText;
        total += prefix;
        if (prefix && !write(ctx, formatText, prefix)) {
            return -1;
        }
        formatText = parse_format__wide(percent, &args, &spec);
        switch (spec.conversion) {
        case 'd':
        case 'i':
            if (spec.length == LENGTH_L) {
                args++;
                value = ((long *)args)[-1];
            } else if (spec.length == LENGTH_LL) {
                args += 2;
                wideValue = *(long long *)(args - 2);
            } else if (spec.length == LENGTH_J) {
                args += 2;
                wideValue = *(long long *)(args - 2);
            } else if (spec.length == LENGTH_Z) {
                args++;
                value = ((unsigned long *)args)[-1];
            } else if (spec.length == LENGTH_T) {
                args++;
                value = ((long *)args)[-1];
            } else {
                args++;
                value = args[-1];
            }
            if (spec.length == LENGTH_H) {
                value = (short)value;
            }
            if (spec.length == LENGTH_LL || spec.length == LENGTH_J) {
                text = longlong2str__wide(wideValue, buffer + BUFFER_SIZE, spec);
                if (text != 0) {
                    length = buffer + (BUFFER_SIZE - 1) - text;
                } else {
                    goto writeRemainingFormat;
                }
            } else {
                text = long2str__wide(value, buffer + BUFFER_SIZE, spec);
                if (text != 0) {
                    length = buffer + (BUFFER_SIZE - 1) - text;
                } else {
                    goto writeRemainingFormat;
                }
            }
            length = buffer + (BUFFER_SIZE - 1) - text;
            break;
        case 'o':
        case 'u':
        case 'x':
        case 'X':
            if (spec.length == LENGTH_L) {
                args++;
                value = ((long *)args)[-1];
            } else if (spec.length == LENGTH_LL) {
                args += 2;
                wideValue = *(long long *)(args - 2);
            } else if (spec.length == LENGTH_J) {
                args += 2;
                wideValue = *(long long *)(args - 2);
            } else if (spec.length == LENGTH_Z) {
                args++;
                value = ((unsigned long *)args)[-1];
            } else if (spec.length == LENGTH_T) {
                args++;
                value = ((long *)args)[-1];
            } else {
                args++;
                value = args[-1];
            }
            if (spec.length == LENGTH_H) {
                value = (u16)value;
            }
            if (spec.length == LENGTH_LL || spec.length == LENGTH_J) {
                text = longlong2str__wide(wideValue, buffer + BUFFER_SIZE, spec);
                if (text != 0) {
                    length = buffer + (BUFFER_SIZE - 1) - text;
                } else {
                    goto writeRemainingFormat;
                }
            } else {
                text = long2str__wide(value, buffer + BUFFER_SIZE, spec);
                if (text != 0) {
                    length = buffer + (BUFFER_SIZE - 1) - text;
                } else {
                    goto writeRemainingFormat;
                }
            }
            length = buffer + (BUFFER_SIZE - 1) - text;
            break;
        case 'f':
        case 'F':
        case 'e':
        case 'E':
        case 'g':
        case 'G':
            if (spec.length == LENGTH_LONG_DOUBLE) {
                args += 2;
                real = *(long double *)(args - 2);
            } else {
                args += 2;
                real = *(double *)(args - 2);
            }
            text = float2str__wide(real, buffer + BUFFER_SIZE, spec);
            if (!text) {
                goto writeRemainingFormat;
            }
            length = buffer + (BUFFER_SIZE - 1) - text;
            break;
        case 'a':
        case 'A':
            if (spec.length == LENGTH_LONG_DOUBLE) {
                args += 2;
                real = *(long double *)(args - 2);
            } else {
                args += 2;
                real = *(double *)(args - 2);
            }
            text = double2hex__wide(real, buffer + BUFFER_SIZE, spec);
            if (!text) {
                goto writeRemainingFormat;
            }
            length = buffer + (BUFFER_SIZE - 1) - text;
            break;
        case 's':
            if (spec.length == LENGTH_WIDE) {
                args++;
                text = (u16 *)args[-1];
                if (!text) {
                    text = gWideEmptyString;
                }
                if (spec.alternate) {
                    length = *text++ & 0xff;
                    if (spec.hasPrecision && length > spec.precision) {
                        length = spec.precision;
                    }
                } else if (spec.hasPrecision) {
                    u16 *end;

                    length = spec.precision;
                    end = FindU16InArray(text, 0, length);
                    if (end) {
                        length = end - text;
                    }
                } else {
                    length = wcslen(text);
                }
            } else {
                int count;

                args++;
                bytes = (char *)args[-1];
                if (!bytes) {
                    bytes = gWideFormatNullString;
                }
                if (spec.alternate) {
                    /* Original library bug, kept: this reads the length from
                     * `text`, but only `bytes` was set for this argument. */
                    count = *text & 0xff;
                    if (spec.hasPrecision && count > spec.precision) {
                        count = spec.precision;
                    }
                } else if (spec.hasPrecision) {
                    char *end;

                    count = spec.precision;
                    end = memchr(bytes, 0, count);
                    if (end) {
                        count = end - bytes;
                    }
                } else {
                    count = Runtime_GetStringLength(bytes);
                }
                length = mbstowcs(buffer, bytes, count);
                if (length < 0) {
                    goto writeRemainingFormat;
                }
                text = buffer;
            }
            break;
        case 'n':
            args++;
            text = (u16 *)args[-1];
            switch (spec.length) {
            case LENGTH_NONE:
                *(int *)text = total;
                break;
            case LENGTH_H:
                *(short *)text = total;
                break;
            case LENGTH_L:
                *(long *)text = total;
                break;
            case LENGTH_J:
                *(long long *)text = total;
                break;
            case LENGTH_Z:
                *(unsigned int *)text = total;
                break;
            case LENGTH_T:
                *(int *)text = total;
                break;
            case LENGTH_LL:
                *(long long *)text = total;
                break;
            }
            continue;
        case 'c':
            text = buffer;
            if (spec.length == LENGTH_WIDE) {
                length = 1;
                args++;
                *text = args[-1];
            } else {
                args++;
                ch = args[-1];
                length = mbtowc(text, &ch, 1);
            }
            break;
        case '%':
            buffer[0] = '%';
            text = buffer;
            length = 1;
            break;
        case 0xffff:
        default:
        writeRemainingFormat:
            length = wcslen(percent);
            if (length && !write(ctx, percent, length)) {
                return -1;
            }
            return total + length;
        }
        int fieldWidth = length;

        if (spec.justify) {
            int padding = spec.justify == PAD_WITH_ZEROS ? '0' : ' ';

            pad = padding;
            if ((*text == '+' || *text == '-' || *text == ' ') && padding == '0') {
                if (!write(ctx, text, 1)) {
                    return -1;
                }
                ++text;
                --length;
            }
            while (fieldWidth < spec.width) {
                if (!write(ctx, &pad, 1)) {
                    return -1;
                }
                ++fieldWidth;
            }
        }
        if (length && !write(ctx, text, length)) {
            return -1;
        }
        if (!spec.justify) {
            while (fieldWidth < spec.width) {
                space = ' ';
                if (!write(ctx, &space, 1)) {
                    return -1;
                }
                ++fieldWidth;
            }
        }
        total += fieldWidth;
    }
    return total;
}
