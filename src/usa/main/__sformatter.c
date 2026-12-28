#include "../game/float_constants.h"

#include "../game/character_tables.h"

#include "game/string_source.h"

typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long s64;
typedef struct {
    unsigned char suppress, width_set, length, conversion;
    int width;
    unsigned char set[32];
} ScanFormat;

extern const char *Runtime_ParseScanFormat(const char *input, ScanFormat *out);
extern int mbtowc(unsigned short *dst, const char *src, unsigned int length);
extern u32 __strtoul(int base, int limit, CharSource fn, void *src, int *consumed, int *negative,
        int *overflow);
extern u64 __strtoull(int base, int limit, CharSource read, void *context, int *consumed,
        int *negative, int *overflow);
extern double __strtold(int max, CharSource read, void *ctx, int *consumed, int *overflow);
extern float _d2f(double);
extern double _f2d(float);

static inline int SPACE(int c) {
    if (c < 0 || c >= 128) {
        return 0;
    }
    return gCharClasses[c] & 0x100;
}

int __sformatter(CharSource read, void *context, const char *format, char *args, int secure) {
    ScanFormat f;
    int count, negative, overflow;
    char ch;
    int eof_s, eof_c;
    int assignments;
    int conversions;
    u32 unsigned_value;
    u64 unsigned_wide;
    int failed;
    char *start_c, *start_s;
    s64 signed_wide;
    int signed_value;
    int chars;
    int fc = *format;
    void *dest;
    int input;
    unsigned int capacity;
    int fits;
    double real;
    int base;
    int space, outside;

    signed_wide = 0;
    failed = 0;
    chars = 0;
    assignments = 0;
    conversions = 0;
    while (fc) {
        outside = 1;
        if (fc >= 0 && fc < 128) {
            outside = 0;
        }
        space = outside ? 0 : (gCharClasses[fc] & 0x100);
        if (space) {
            do {
                fc = *++format;
                outside = 1;
                if (fc >= 0 && fc < 128) {
                    outside = 0;
                }
                space = outside ? 0 : (gCharClasses[fc] & 0x100);
            } while (space);
            if (!failed) {
                while (ch = read(context, 0, 0), SPACE(ch)) {
                    ++chars;
                }
                read(context, ch, 1);
            }
        } else if (fc != '%' && !failed) {
            ch = read(context, 0, 0);
            if ((unsigned char)fc != ch) {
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
            format = Runtime_ParseScanFormat(format, &f);
            if (!f.suppress && f.conversion != '%') {
                args += 4;
                dest = ((void **)args)[-1];
            } else {
                dest = 0;
            }
            if (f.conversion != 'n' && !failed && read(context, 0, 2)) {
                if (!secure) {
                    break;
                }
                failed = 1;
            }
            switch (f.conversion) {
            case 'd':
                base = 10;
                goto scan_signed;
            case 'i':
                base = 0;
            scan_signed:
                if (failed) {
                    signed_value = 0;
                    signed_wide = 0;
                } else {
                    if (f.length == 7 || f.length == 4) {
                        unsigned_wide = __strtoull(base, f.width, read, context, &count, &negative,
                            &overflow);
                    } else {
                        unsigned_value = __strtoul(base, f.width, read, context, &count, &negative,
                            &overflow);
                    }
                    if (!count) {
                        if (!secure) {
                            goto done;
                        }
                        failed = 1;
                        signed_value = 0;
                        signed_wide = 0;
                    } else {
                        chars += count;
                        if (f.length == 7 || f.length == 4) {
                            if (negative) {
                                signed_wide = -unsigned_wide;
                            } else {
                                signed_wide = unsigned_wide;
                            }
                        } else {
                            if (negative) {
                                signed_value = -unsigned_value;
                            } else {
                                signed_value = unsigned_value;
                            }
                        }
                    }
                }
                if (dest) {
                    switch (f.length) {
                    case 0:
                        *(int *)dest = signed_value;
                        break;
                    case 1:
                        *(signed char *)dest = signed_value;
                        break;
                    case 2:
                        *(short *)dest = signed_value;
                        break;
                    case 3:
                        *(long *)dest = signed_value;
                        break;
                    case 4:
                        *(s64 *)dest = signed_wide;
                        break;
                    case 5:
                        *(int *)dest = signed_value;
                        break;
                    case 6:
                        *(int *)dest = signed_value;
                        break;
                    case 7:
                        *(s64 *)dest = signed_wide;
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
                goto scan_unsigned;
            case 'u':
                base = 10;
                goto scan_unsigned;
            case 'x':
            case 'X':
                base = 16;
            scan_unsigned:
                if (failed) {
                    unsigned_value = 0;
                    unsigned_wide = 0;
                } else {
                    if (f.length == 7 || f.length == 4) {
                        unsigned_wide = __strtoull(base, f.width, read, context, &count, &negative,
                            &overflow);
                    } else {
                        unsigned_value = __strtoul(base, f.width, read, context, &count, &negative,
                            &overflow);
                    }
                    if (!count) {
                        if (!secure) {
                            goto done;
                        }
                        failed = 1;
                        unsigned_value = 0;
                        unsigned_wide = 0;
                    } else {
                        chars += count;
                        if (negative) {
                            if (f.length == 7) {
                                unsigned_wide = -unsigned_wide;
                            } else {
                                unsigned_value = -unsigned_value;
                            }
                        }
                    }
                }
                if (dest) {
                    switch (f.length) {
                    case 0:
                        *(unsigned int *)dest = unsigned_value;
                        break;
                    case 1:
                        *(unsigned char *)dest = unsigned_value;
                        break;
                    case 2:
                        *(unsigned short *)dest = unsigned_value;
                        break;
                    case 3:
                        *(unsigned long *)dest = unsigned_value;
                        break;
                    case 4:
                        *(u64 *)dest = unsigned_wide;
                        break;
                    case 5:
                        *(unsigned int *)dest = unsigned_value;
                        break;
                    case 6:
                        *(unsigned int *)dest = unsigned_value;
                        break;
                    case 7:
                        *(u64 *)dest = unsigned_wide;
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
                    real = __strtold(f.width, read, context, &count, &overflow);
                    if (!count) {
                        if (!secure) {
                            goto done;
                        }
                        failed = 1;
                        real = _f2d(gFloatNanBits.value);
                    } else {
                        chars += count;
                    }
                }
                if (dest) {
                    switch (f.length) {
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
                if (!f.width_set) {
                    f.width = 1;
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
                    start_c = dest;
                    eof_c = -1;
                    while (f.width-- && (!secure || (fits = capacity > count)) && (input =
                        read(context, 0, 0)) != eof_c) {
                        ch = input;
                        if (f.length != 10) {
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
                            goto done;
                        }
                        failed = 1;
                        if (capacity) {
                            *start_c = 0;
                        }
                        break;
                    }
                    chars += count;
                    ++assignments;
                } else {
                    count = 0;
                    eof_c = -1;
                    while (f.width-- && (input = read(context, 0, 0)) != eof_c) {
                        ch = input;
                        ++count;
                    }
                    ch = input;
                    if (!count) {
                        goto done;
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
                        goto done;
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
                    start_s = dest;
                    eof_s = -1;
                    while (f.width-- && (!secure || (fits = capacity >= count)) && (input =
                        read(context, 0, 0)) != eof_s) {
                        ch = input;
                        if (!(f.set[(unsigned char)ch >> 3] & (1 << (ch & 7)))) {
                            break;
                        }
                        if (f.length != 10) {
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
                            goto done;
                        }
                        failed = 1;
                        if (capacity) {
                            *start_s = 0;
                        }
                        break;
                    }
                    chars += count;
                    if (f.length == 10) {
                        *(unsigned short *)dest = 0;
                    } else {
                        *(char *)dest = 0;
                    }
                    ++ assignments;
                } else {
                    count = 0;
                    eof_s = -1;
                    while (f.width-- && (input = read(context, 0, 0)) != eof_s) {
                        ch = input;
                        if (!(f.set[(unsigned char)ch >> 3] & (1 << (ch & 7)))) {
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
                if (f.width >= 0) {
                    read(context, ch, 1);
                }
                ++ conversions;
                break;
            case 'n':
                if (dest) {
                    switch (f.length) {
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
                goto done;
            }
        }
        fc = *format;
    }
done:
    if (read(context, 0, 2) && !conversions) {
        return -1;
    }
    return assignments;
}
