typedef struct {
    unsigned char pad, sign, precision, alternate, length, conversion;
    int width, digits;
} Format;

char *long2str(unsigned int value, char *end, Format format) {
    unsigned int base;
    char *p = end;
    int count;
    int negative = 0;
    int digit;
    int precision = format.digits;

    count = 0;
    *--p = 0;
    if (value == 0 && precision == 0) {
        if (!format.alternate || format.conversion != 'o') {
            return p;
        }
    }
    switch (format.conversion) {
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
        } else if (format.conversion == 'x') {
            digit += 0x57;
        } else {
            digit += 0x37;
        }
        *--p = digit;
        ++count;
    } while (value != 0);
    if (base == 8 && format.alternate && *p != '0') {
        *--p = '0';
        ++count;
    }
    if (format.pad == 2) {
        precision = format.width;
        if (negative || format.sign) {
            --precision;
        }
        if (base == 16 && format.alternate) {
            precision -= 2;
        }
    }
    if (precision + (end - p) > 0x1fd) {
        return 0;
    }
    while (count < precision) {
        *--p = '0';
        ++count;
    }
    if (base == 16 && format.alternate) {
        *--p = format.conversion;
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
