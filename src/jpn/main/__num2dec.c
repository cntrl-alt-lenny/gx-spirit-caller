/* The request gives the number of digits at +2. In the output the same offset
 * holds the power of ten of the last digit after conversion to characters. */
typedef struct {
    unsigned char unk00;
    short requestedDigits;
} DigitRequest;

typedef struct {
    unsigned char negative, unk01;
    short power10;
    unsigned char used, digitBytes[32];
} BaseTen;

extern void __num2dec_internal(BaseTen *out, double value);
extern void __rounddec(BaseTen *, int count);

void __num2dec(const DigitRequest *fmt, double value, BaseTen *p) {
    int count = fmt->requestedDigits;
    int i;

    __num2dec_internal(p, value);
    if (p->digitBytes[0] > 9) {
        return;
    }
    if (count > 32) {
        count = 32;
    }
    __rounddec(p, count);
    while (p->used < count) {
        p->digitBytes[p->used++] = 0;
    }
    p->power10 -= p->used - 1;
    for (i = 0; i < p->used; i++) {
        p->digitBytes[i] += 0x30;
    }
}
