#include "../game/format_text.h"
#include "../game/runtime_string.h"
#include "../game/float_constants.h"

#include "../game/character_tables.h"

#include "../game/string_source.h"

typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long s64;
typedef struct {
    unsigned char suppress, widthSet, length, conversion;
    int width;
    unsigned char set[32];
} ScanFormat;

extern const char *Runtime_ParseScanFormat(const char *input, ScanFormat *out);
extern u64 __strtoull(int base, int limit, CharSource read, void *context, int *consumed,
        int *negative, int *overflow);
extern float _d2f(double);
extern double _f2d(float);

static inline int SPACE(int c) {
    if (c < 0 || c >= 128) {
        return 0;
    }
    return gCharClasses[c] & 0x100;
}

int __sformatter(CharSource read, void *context, const char *format, char *args, int secure) {
    ScanFormat spec;
    int count, negative, overflow;
    char ch;
    int stringEof, charEof;
    int assignments;
    int conversions;
    u32 unsignedValue;
    u64 unsignedWide;
    int failed;
    char *charStart, *stringStart;
    s64 signedWide;
    int signedValue;
    int chars;
    int formatChar = *format;
    void *dest;
    int input;
    unsigned int capacity;
    int fits;
    double real;
    int base;
    int space, outside;

    signedWide = 0;
    failed = 0;
    chars = 0;
    assignments = 0;
    conversions = 0;
    while (formatChar) {
        outside = 1;
        if (formatChar >= 0 && formatChar < 128) {
            outside = 0;
        }
        space = outside ? 0 : (gCharClasses[formatChar] & 0x100);
        if (space) {
            do {
                formatChar = *++format;
                outside = 1;
                if (formatChar >= 0 && formatChar < 128) {
                    outside = 0;
                }
                space = outside ? 0 : (gCharClasses[formatChar] & 0x100);
            } while (space);
            if (!failed) {
                while (ch = read(context, 0, 0), SPACE(ch)) {
                    ++chars;
                }
                read(context, ch, 1);
            }
        } else if (formatChar != '%' && !failed) {
            ch = read(context, 0, 0);
            if ((unsigned char)formatChar != ch) {
                read(context, ch, 1);
                if (!secure) {
                    break;
                }
                failed = 1;
                ++format;
            } else {
                ++chars;
                ++format;
            }
        } else {
            format = Runtime_ParseScanFormat(format, &spec);
            if (!spec.suppress && spec.conversion != '%') {
                args += 4;
                dest = ((void **)args)[-1];
            } else {
                dest = 0;
            }
            if (spec.conversion != 'n' && !failed && read(context, 0, 2)) {
                if (!secure) {
                    break;
                }
                failed = 1;
            }
            switch (spec.conversion) {
            case 'd':
                base = 10;
                goto scanSigned;
            case 'i':
                base = 0;
            scanSigned:
                if (failed) {
                    signedValue = 0;
                    signedWide = 0;
                } else {
                    if (spec.length == 7 || spec.length == 4) {
                        unsignedWide = __strtoull(base, spec.width, read, context, &count,
                            &negative, &overflow);
                    } else {
                        unsignedValue = __strtoul(base, spec.width, read, context, &count,
                            &negative, &overflow);
                    }
                    if (!count) {
                        if (!secure) {
                            goto finishScan;
                        }
                        failed = 1;
                        signedValue = 0;
                        signedWide = 0;
                    } else {
                        chars += count;
                        if (spec.length == 7 || spec.length == 4) {
                            if (negative) {
                                signedWide = -unsignedWide;
                            } else {
                                signedWide = unsignedWide;
                            }
                        } else {
                            if (negative) {
                                signedValue = -unsignedValue;
                            } else {
                                signedValue = unsignedValue;
                            }
                        }
                    }
                }
                if (dest) {
                    switch (spec.length) {
                    case 0:
                        *(int *)dest = signedValue;
                        break;
                    case 1:
                        *(signed char *)dest = signedValue;
                        break;
                    case 2:
                        *(short *)dest = signedValue;
                        break;
                    case 3:
                        *(long *)dest = signedValue;
                        break;
                    case 4:
                        *(s64 *)dest = signedWide;
                        break;
                    case 5:
                        *(int *)dest = signedValue;
                        break;
                    case 6:
                        *(int *)dest = signedValue;
                        break;
                    case 7:
                        *(s64 *)dest = signedWide;
                        break;
                    }
                    if (!failed) {
                        ++assignments;
                    }
                }
                ++ conversions;
                break;
            case 'o':
                base = 8;
                goto scanUnsigned;
            case 'u':
                base = 10;
                goto scanUnsigned;
            case 'x':
            case 'X':
                base = 16;
            scanUnsigned:
                if (failed) {
                    unsignedValue = 0;
                    unsignedWide = 0;
                } else {
                    if (spec.length == 7 || spec.length == 4) {
                        unsignedWide = __strtoull(base, spec.width, read, context, &count,
                            &negative, &overflow);
                    } else {
                        unsignedValue = __strtoul(base, spec.width, read, context, &count,
                            &negative, &overflow);
                    }
                    if (!count) {
                        if (!secure) {
                            goto finishScan;
                        }
                        failed = 1;
                        unsignedValue = 0;
                        unsignedWide = 0;
                    } else {
                        chars += count;
                        if (negative) {
                            if (spec.length == 7) {
                                unsignedWide = -unsignedWide;
                            } else {
                                unsignedValue = -unsignedValue;
                            }
                        }
                    }
                }
                if (dest) {
                    switch (spec.length) {
                    case 0:
                        *(unsigned int *)dest = unsignedValue;
                        break;
                    case 1:
                        *(unsigned char *)dest = unsignedValue;
                        break;
                    case 2:
                        *(unsigned short *)dest = unsignedValue;
                        break;
                    case 3:
                        *(unsigned long *)dest = unsignedValue;
                        break;
                    case 4:
                        *(u64 *)dest = unsignedWide;
                        break;
                    case 5:
                        *(unsigned int *)dest = unsignedValue;
                        break;
                    case 6:
                        *(unsigned int *)dest = unsignedValue;
                        break;
                    case 7:
                        *(u64 *)dest = unsignedWide;
                        break;
                    }
                    if (!failed) {
                        ++assignments;
                    }
                }
                ++ conversions;
                break;
            case 'a':
            case 'A':
            case 'e':
            case 'E':
            case 'f':
            case 'F':
            case 'g':
            case 'G':
                if (failed) {
                    real = _f2d(gFloatNanBits.value);
                } else {
                    real = __strtold(spec.width, read, context, &count, &overflow);
                    if (!count) {
                        if (!secure) {
                            goto finishScan;
                        }
                        failed = 1;
                        real = _f2d(gFloatNanBits.value);
                    } else {
                        chars += count;
                    }
                }
                if (dest) {
                    switch (spec.length) {
                    case 0:
                        *(float *)dest = _d2f(real);
                        break;
                    case 8:
                        *(double *)dest = real;
                        break;
                    case 9:
                        *(double *)dest = real;
                        break;
                    }
                    if (!failed) {
                        ++assignments;
                    }
                }
                ++ conversions;
                break;
            case 'c':
                if (!spec.widthSet) {
                    spec.width = 1;
                }
                if (dest) {
                    if (secure) {
                        args += 4;
                        capacity = ((unsigned int *)args)[-1];
                        fits = 1;
                    }
                    count = 0;
                    if (failed) {
                        if (capacity) {
                            *(char *)dest = 0;
                        }
                        break;
                    }
                    charStart = dest;
                    charEof = -1;
                    while (spec.width-- && (!secure || (fits = capacity > count)) && (input =
                        read(context, 0, 0)) != charEof) {
                        ch = input;
                        if (spec.length != 10) {
                            *(char *)dest = ch;
                            dest = (char *)dest + 1;
                        } else {
                            mbtowc(dest, &ch, 1);
                            dest = (char *)dest + 1;
                        }
                        ++ count;
                    }
                    ch = input;
                    if (!count || (secure && !fits)) {
                        if (!secure) {
                            goto finishScan;
                        }
                        failed = 1;
                        if (capacity) {
                            *charStart = 0;
                        }
                        break;
                    }
                    chars += count;
                    ++assignments;
                } else {
                    count = 0;
                    charEof = -1;
                    while (spec.width-- && (input = read(context, 0, 0)) != charEof) {
                        ch = input;
                        ++count;
                    }
                    ch = input;
                    if (!count) {
                        goto finishScan;
                    }
                }
                ++ conversions;
                break;
            case '%':
                if (failed) {
                    break;
                }
                while (ch = read(context, 0, 0), SPACE(ch)) {
                    ++chars;
                }
                if (ch != '%') {
                    read(context, ch, 1);
                    if (!secure) {
                        goto finishScan;
                    }
                    failed = 1;
                    break;
                }
                ++ chars;
                break;
            case 's':
                if (!failed) {
                    ch = read(context, 0, 0);
                    while (SPACE(ch)) {
                        ++chars;
                        ch = read(context, 0, 0);
                    }
                    read(context, ch, 1);
                }
            case '[':
                if (dest) {
                    if (secure) {
                        args += 4;
                        capacity = ((unsigned int *)args)[-1] - 1;
                        fits = 1;
                    }
                    count = 0;
                    if (failed) {
                        if (capacity) {
                            *(char *)dest = 0;
                        }
                        break;
                    }
                    stringStart = dest;
                    stringEof = -1;
                    while (spec.width-- && (!secure || (fits = capacity >= count)) && (input =
                        read(context, 0, 0)) != stringEof) {
                        ch = input;
                        if (!(spec.set[(unsigned char)ch >> 3] & (1 << (ch & 7)))) {
                            break;
                        }
                        if (spec.length != 10) {
                            *(char *)dest = ch;
                            dest = (char *)dest + 1;
                        } else {
                            mbtowc(dest, &ch, 1);
                            dest = (char *)dest + 2;
                        }
                        ++ count;
                    }
                    ch = input;
                    if (!count || (secure && !fits)) {
                        read(context, ch, 1);
                        if (!secure) {
                            goto finishScan;
                        }
                        failed = 1;
                        if (capacity) {
                            *stringStart = 0;
                        }
                        break;
                    }
                    chars += count;
                    if (spec.length == 10) {
                        *(unsigned short *)dest = 0;
                    } else {
                        *(char *)dest = 0;
                    }
                    ++ assignments;
                } else {
                    count = 0;
                    stringEof = -1;
                    while (spec.width-- && (input = read(context, 0, 0)) != stringEof) {
                        ch = input;
                        if (!(spec.set[(unsigned char)ch >> 3] & (1 << (ch & 7)))) {
                            break;
                        }
                        ++ count;
                    }
                    ch = input;
                    if (!count) {
                        read(context, ch, 1);
                        break;
                    }
                    chars += count;
                }
                if (spec.width >= 0) {
                    read(context, ch, 1);
                }
                ++ conversions;
                break;
            case 'n':
                if (dest) {
                    switch (spec.length) {
                    case 0:
                        *(int *)dest = chars;
                        break;
                    case 2:
                        *(short *)dest = chars;
                        break;
                    case 3:
                        *(long *)dest = chars;
                        break;
                    case 1:
                        *(signed char *)dest = chars;
                        break;
                    case 7:
                        *(s64 *)dest = chars;
                        break;
                    }
                }
                break;
            case 255:
            default:
                goto finishScan;
            }
        }
        formatChar = *format;
    }
finishScan:
    if (read(context, 0, 2) && !conversions) {
        return -1;
    }
    return assignments;
}
