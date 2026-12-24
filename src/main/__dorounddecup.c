/* A carry past the first digit raises the power of ten. */
typedef struct {
    unsigned char negative, unk01;
    short power10;
    unsigned char used, digitBytes[32];
} BaseTen;

void __dorounddecup(BaseTen *d, int n) {
    unsigned char *first = d->digitBytes;
    unsigned char *p = first + n - 1;

    while (1) {
        if (*p < 9) {
            (*p)++;
            return;
        }
        if (p == first) {
            *p = 1;
            d->power10++;
            return;
        }
        *p-- = 0;
    }
}
