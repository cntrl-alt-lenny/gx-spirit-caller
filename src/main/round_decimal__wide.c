typedef struct {
    unsigned char negative;
    short power10;
    unsigned char used;
    signed char digitBytes[1];
} BaseTen;

void round_decimal__wide(BaseTen *value, int n) {
    signed char *base, *p, *end;
    signed char digit;
    int carry;

    if (n < 0) {
    reset_to_zero:
        value->power10 = 0;
        value->used = 1;
        value->digitBytes[0] = '0';
        return;
    }
    if (n >= value->used) {
        return;
    }
    base = value->digitBytes;
    p = base + n + 1;
    digit = *--p - '0';
    if (digit == 5) {
        end = base + value->used;
        do {
            --end;
        } while (end > p && *end == '0');
        if (end == p) {
            carry = p[-1] & 1;
        } else {
            carry = 1;
        }
    } else {
        carry = digit > 5;
    }
    while (n != 0) {
        digit = *--p - '0' + carry;
        carry = digit > 9;
        if (carry != 0 || digit == 0) {
            --n;
        } else {
            *p = digit + '0';
            break;
        }
    }
    if (carry != 0) {
        value->power10++;
        value->used = 1;
        value->digitBytes[0] = '1';
        return;
    }
    /* Both zero-result paths share the reset and return. */
    if (n == 0) {
        goto reset_to_zero;
    }
    value->used = n;
}
