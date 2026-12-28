#include "game/types.h"

typedef short s16;
typedef unsigned long long u64;
typedef long long s64;

/* Where the text goes. `cursor` also moves on when there is no `room` left. */
typedef struct TextSink {
    u32 room;
    char *cursor;
    char *start;
} TextSink;

typedef char *ArgCursor;

/* Moves past the next argument, which fills whole words, and reads it. */
#define SLOT_SIZE(type) ((sizeof(type) + 3) & ~3)
#define NEXT_ARG(args, type) (*(type *)(((args) += SLOT_SIZE(type)) - SLOT_SIZE(type)))

#define IS_DIGIT(c) ((c) >= '0' && (c) <= '9')

/* What stands between the % and the letter, and what the letter adds. */
enum {
    SPEC_SPACE = 0x0001,
    SPEC_PLUS = 0x0002,
    SPEC_ALTERNATE = 0x0004,
    SPEC_LEFT = 0x0008,
    SPEC_ZERO = 0x0010,
    SPEC_LONG = 0x0020,
    SPEC_SHORT = 0x0040,
    SPEC_LONG_LONG = 0x0080,
    SPEC_CHAR = 0x0100,
    SPEC_UNSIGNED = 0x1000
};

extern void string_put_char(TextSink *sink, char c);
extern void string_fill_char(TextSink *sink, char val, int count);
extern void string_put_string(TextSink *sink, const char *source, int count);

/* First byte of a two-byte Shift-JIS character: 0x81 to 0x9f or 0xe0 to 0xfc. */
static inline int IsLeadByte(u8 c) {
    return (u32)((c ^ 0x20) - 0xa1) < 0x3c;
}

/* Writes `format` with its arguments to `out` and ends the text with a zero, cut to `size` bytes.
 * Returns the length of the whole text, also when it was cut.
 *   %[flags][width or *][.precision or *][hh, h, l, ll] and one of  d i o u x X p c s n %
 * A specification that is not understood is copied as it stands. Two-byte characters (Shift-JIS)
 * are copied as pairs. */
int Os_FormatTextToBuffer(char *out, u32 size, const char *format, ArgCursor args) {
    char digits[24];
    char prefix[2];
    TextSink sink;
    int width;
    int count;
    int prefixCount;
    int flags;
    int zeros;
    int precision;
    u64 value;
    int base;
    int letterOffset;
    const char *spec;
    char c;

    sink.room = size;
    sink.start = out;
    sink.cursor = out;

    while (*format != '\0') {
        /* Read as s8 only to match: otherwise the value from the loop test is used again. */
        c = *(const s8 *)format;
        if (IsLeadByte(c)) {
            string_put_char(&sink, c);
            if (*++format != '\0') {
                string_put_char(&sink, *format++);
            }
            continue;
        }
        if (c != '%') {
            format++;
            string_put_char(&sink, c);
            continue;
        }
        flags = 0;
        width = 0;
        precision = -1;
        base = 10;
        letterOffset = 'a' - 10;
        spec = format;

        for (;;) {
            c = *++format;
            switch (c) {
            case '+':
                /* Only counts directly after a space. */
                if (format[-1] != ' ') {
                    break;
                }
                flags |= SPEC_PLUS;
                continue;
            case ' ':
                flags |= SPEC_SPACE;
                continue;
            case '-':
                flags |= SPEC_LEFT;
                continue;
            case '0':
                flags |= SPEC_ZERO;
                continue;
            }
            break;
        }

        if (c == '*') {
            width = NEXT_ARG(args, int);
            format++;
            if (width < 0) {
                width = -width;
                flags |= SPEC_LEFT;
            }
        } else {
            while (IS_DIGIT(*format)) {
                width = width * 10 + *format++ - '0';
            }
        }

        if (*format == '.') {
            format++;
            precision = 0;
            if (*format == '*') {
                precision = NEXT_ARG(args, int);
                format++;
                if (precision < 0) {
                    precision = -1;
                }
            } else {
                while (IS_DIGIT(*format)) {
                    precision = precision * 10 + *format++ - '0';
                }
            }
        }

        switch (*format) {
        case 'h':
            if (*++format != 'h') {
                flags |= SPEC_SHORT;
            } else {
                format++;
                flags |= SPEC_CHAR;
            }
            break;
        case 'l':
            if (*++format != 'l') {
                flags |= SPEC_LONG;
            } else {
                format++;
                flags |= SPEC_LONG_LONG;
            }
            break;
        }

        switch (*format) {
        case 'd':
        case 'i':
            goto number;
        case 'o':
            base = 8;
            flags |= SPEC_UNSIGNED;
            goto number;
        case 'u':
            flags |= SPEC_UNSIGNED;
            goto number;
        case 'X':
            letterOffset = 'A' - 10;
            goto hexadecimal;
        case 'p':
            flags |= SPEC_ALTERNATE;
            precision = 8;
            goto hexadecimal;
        case 'c': {
            int letter;

            if (precision >= 0) {
                goto literal;
            }
            letter = NEXT_ARG(args, int);
            if (flags & SPEC_LEFT) {
                string_put_char(&sink, letter);
                string_fill_char(&sink, ' ', width - 1);
            } else {
                string_fill_char(&sink, (flags & SPEC_ZERO) ? '0' : ' ', width - 1);
                string_put_char(&sink, letter);
            }
            format++;
            continue;
        }
        case 's': {
            int length = 0;
            const char *text = NEXT_ARG(args, const char *);

            if (precision < 0) {
                while (text[length] != '\0') {
                    length++;
                }
            } else {
                while (length < precision && text[length] != '\0') {
                    length++;
                }
            }
            width -= length;
            if (flags & SPEC_LEFT) {
                string_put_string(&sink, text, length);
                string_fill_char(&sink, ' ', width);
            } else {
                string_fill_char(&sink, (flags & SPEC_ZERO) ? '0' : ' ', width);
                string_put_string(&sink, text, length);
            }
            format++;
            continue;
        }
        case 'n': {
            int written = sink.cursor - sink.start;

            if (flags & SPEC_CHAR) {
                /* Nothing is stored, and the argument is not passed over. */
            } else if (flags & SPEC_SHORT) {
                *NEXT_ARG(args, s16 *) = written;
            } else if (flags & SPEC_LONG_LONG) {
                *NEXT_ARG(args, s64 *) = written;
            } else {
                *NEXT_ARG(args, int *) = written;
            }
            format++;
            continue;
        }
        case '%':
            if (spec + 1 != format) {
                goto literal;
            }
            string_put_char(&sink, *format++);
            continue;
        default:
        literal:
            string_put_string(&sink, spec, format - spec);
            continue;
        case 'x':
        hexadecimal:
            base = 16;
            flags |= SPEC_UNSIGNED;
            break;
        }

number:
        prefixCount = 0;
        if (flags & SPEC_LEFT) {
            flags &= ~SPEC_ZERO;
        }
        if (precision >= 0) {
            flags &= ~SPEC_ZERO;
        } else {
            precision = 1;
        }
        if (flags & SPEC_UNSIGNED) {
            if (flags & SPEC_CHAR) {
                value = NEXT_ARG(args, u8);
            } else if (flags & SPEC_SHORT) {
                value = NEXT_ARG(args, u16);
            } else if (flags & SPEC_LONG_LONG) {
                value = NEXT_ARG(args, u64);
            } else {
                value = NEXT_ARG(args, u32);
            }
            flags &= ~(SPEC_PLUS | SPEC_SPACE);
            if (flags & SPEC_ALTERNATE) {
                if (base == 16) {
                    if (value != 0) {
                        prefix[0] = letterOffset + ('x' - 'a' + 10);
                        prefix[1] = '0';
                        prefixCount = 2;
                    }
                } else if (base == 8) {
                    prefix[0] = '0';
                    prefixCount = 1;
                }
            }
        } else {
            if (flags & SPEC_CHAR) {
                value = NEXT_ARG(args, s8);
            } else if (flags & SPEC_SHORT) {
                value = NEXT_ARG(args, s16);
            } else if (flags & SPEC_LONG_LONG) {
                value = NEXT_ARG(args, u64);
            } else {
                value = NEXT_ARG(args, s32);
            }
            if ((value >> 32) & 0x80000000) {
                value = ~value + 1;
                prefix[0] = '-';
                prefixCount = 1;
            } else if (value != 0 || precision != 0) {
                if (flags & SPEC_PLUS) {
                    prefix[0] = '+';
                    prefixCount = 1;
                } else if (flags & SPEC_SPACE) {
                    prefix[0] = ' ';
                    prefixCount = 1;
                }
            }
        }

        count = 0;
        switch (base) {
        case 8:
            while (value != 0) {
                int digit = value & 7;

                value >>= 3;
                digits[count++] = digit + '0';
            }
            break;
        case 10:
            if (value >> 32 == 0) {
                u32 low = value;

                while (low != 0) {
                    u32 rest = low / 10;
                    int digit = low - rest * 10;

                    low = rest;
                    digits[count++] = digit + '0';
                }
            } else {
                while (value != 0) {
                    u64 rest = value / 10;

                    digits[count++] = (int)(value - rest * 10) + '0';
                    value = rest;
                }
            }
            break;
        case 16:
            while (value != 0) {
                int digit = value & 15;

                value >>= 4;
                digits[count++] = digit < 10 ? digit + '0' : digit + letterOffset;
            }
            break;
        }

        if (prefixCount > 0 && prefix[0] == '0') {
            digits[count++] = '0';
            prefixCount = 0;
        }
        zeros = precision - count;
        if (flags & SPEC_ZERO) {
            if (zeros < width - count - prefixCount) {
                zeros = width - count - prefixCount;
            }
        }
        if (zeros > 0) {
            width -= zeros;
        }
        width -= prefixCount + count;
        if (!(flags & SPEC_LEFT)) {
            string_fill_char(&sink, ' ', width);
        }
        while (prefixCount > 0) {
            string_put_char(&sink, prefix[--prefixCount]);
        }
        string_fill_char(&sink, '0', zeros);
        while (count > 0) {
            string_put_char(&sink, digits[--count]);
        }
        if (flags & SPEC_LEFT) {
            string_fill_char(&sink, ' ', width);
        }
        format++;
    }

    if (sink.room != 0) {
        *sink.cursor = '\0';
    } else if (size != 0) {
        *(sink.start + size - 1) = '\0';
    }
    return sink.cursor - sink.start;
}
