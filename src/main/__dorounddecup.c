/* __dorounddecup: add one to the last of n decimal digits and carry leftwards; a
 * carry out of the first digit leaves 1 there and raises the exponent. The
 * return after the endless loop (0x020b0448) is unreachable. */
typedef struct {
    unsigned char sign, pad;
    short exponent;
    unsigned char count, digits[32];
} Decimal;

void __dorounddecup(Decimal *d, int n) {
    unsigned char *first = d->digits;
    unsigned char *p = first + n - 1;

    while (1) {
        if (*p < 9) {
            (*p)++;
            return;
        }
        if (p == first) {
            *p = 1;
            d->exponent++;
            return;
        }
        *p-- = 0;
    }
}
