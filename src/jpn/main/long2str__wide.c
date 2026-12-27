typedef unsigned short u16;
typedef unsigned char u8;
typedef struct {
    u8 align, sign, precision_set, alternate, length;
    u16 conversion;
    int width, precision;
} Format; /* `%` and `/` below share one call to _u32_div_f, which returns both results. */
u16 *long2str__wide(unsigned int value, u16 *end, Format fmt) {
    unsigned int base;
    u16 *p;
    int count;
    int precision;
    u16 conversion;
    int digit;
    u8 sign;
    u8 alternate;
    int width;
    int negative;

    negative = 0;
    p = end;
    precision = fmt.precision;
    count = 0;
    *--p = 0;
    alternate = fmt.alternate;
    conversion = fmt.conversion;
    width = fmt.width;
    sign = fmt.sign;
    if (value == 0 && precision == 0 && !(alternate && conversion == 'o')) {
        return p;
    }
    switch (conversion) {
    case 'd':
    case 'i':
        base = 10;
        if ((int)value < 0) {
            if (value != 0x80000000) {
                value = -value;
            }
            negative = 1;
        }
        break;
    case 'o':
        base = 8;
        sign = 0;
        break;
    case 'u':
        base = 10;
        sign = 0;
        break;
    case 'x':
    case 'X':
        base = 16;
        sign = 0;
        break;
    }
    do {
        digit = value % base;
        value /= base;
        if (digit < 10) {
            digit += '0';
        } else if (conversion == 'x') {
            digit += 0x57;
        } else {
            digit += 0x37;
        }
        *--p = digit;
        count++;
    } while (value != 0);
    if (base == 8 && alternate && *p != '0') {
        *--p = '0';
        count++;
    }
    if (fmt.align == 2) {
        precision = width;
        if (negative || sign) {
            precision--;
        }
        if (base == 16 && alternate) {
            precision -= 2;
        }
    }
    if (end - p + precision > 0x1fd) {
        return 0;
    }
    while (count < precision) {
        *--p = '0';
        count++;
    }
    if (base == 16 && alternate) {
        *--p = conversion;
        *--p = '0';
    }
    if (negative) {
        *--p = '-';
    } else if (sign == 1) {
        *--p = '+';
    } else if (sign == 2) {
        *--p = ' ';
    }
    return p;
}
