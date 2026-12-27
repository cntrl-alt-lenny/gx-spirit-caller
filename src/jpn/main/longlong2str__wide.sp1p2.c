typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef struct {
    u8 align, sign, precision_set, alternate, length;
    u16 conversion;
    int width, digits;
} Format;
/* 64-bit version of long2str__wide (wide characters): format an integer backwards
 * from `end`; 0 if it does not fit. */
u16 *longlong2str__wide(u64 value, u16 *end, Format format) {
    u16 conversion = format.conversion;
    int negative = 0;
    u64 base;
    u16 *p = end;
    int digit;
    int count = 0;

    *--p = '\0';
    if (value == 0 && format.digits == 0) {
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
    if (format.align == 2) {
        format.digits = format.width;
        if (negative || format.sign) {
            --format.digits;
        }
        if (base == 16 && format.alternate) {
            format.digits -= 2;
        }
    }
    if ((end - p) + format.digits > 509) {
        return 0;
    }
    while (count < format.digits) {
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
