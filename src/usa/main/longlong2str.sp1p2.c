#include "../game/base_ten.h"

typedef unsigned long long u64;

/* 64-bit version of long2str: format an integer backwards from `end`; 0 if it
 * does not fit. */
char *longlong2str(u64 value, char *end, PrintfFormat format) {
    u64 base;
    char *p = end;
    int negative = 0;
    int count = 0;
    int digit;
    int conversion = format.conversion;

    *--p = '\0';
    if (value == 0 && format.precision == 0) {
        if (!format.alternate || conversion != 'o') {
            return p;
        }
    }
    switch (conversion) {
    case 'd':
    case 'i':
        base = 10;
        if ((long long) value < 0) {
            if (value != 0x8000000000000000ULL) {
                value = -value;
            }
            negative = 1;
        }
        break;
    case 'o':
        base = 8;
        format.sign = 0;
        break;
    case 'u':
        base = 10;
        format.sign = 0;
        break;
    case 'x':
    case 'X':
        base = 16;
        format.sign = 0;
        break;
    }
    do {
        digit = value % base;
        value /= base;
        if (digit < 10) {
            digit += '0';
        } else if (conversion == 'x') {
            digit += 'a' - 10;
        } else {
            digit += 'A' - 10;
        }
        *--p = digit;
        ++count;
    } while (value != 0);
    if (base == 8 && format.alternate && *p != '0') {
        *--p = '0';
        ++count;
    }
    if (format.justify == 2) {
        format.precision = format.width;
        if (negative || format.sign) {
            --format.precision;
        }
        if (base == 16 && format.alternate) {
            format.precision -= 2;
        }
    }
    if (format.precision + (end - p) > 509) {
        return 0;
    }
    while (count < format.precision) {
        *--p = '0';
        ++count;
    }
    if (base == 16 && format.alternate) {
        *--p = conversion;
        *--p = '0';
    }
    if (negative) {
        *--p = '-';
    } else if (format.sign == 1) {
        *--p = '+';
    } else if (format.sign == 2) {
        *--p = ' ';
    }
    return p;
}
