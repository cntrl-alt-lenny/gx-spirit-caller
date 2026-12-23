typedef struct { unsigned char sign,pad; short exponent; unsigned char count,digits[32]; } Decimal;
extern void __num2dec_internal(Decimal *, double);
extern void __rounddec(Decimal *, int);
void __num2dec(Decimal *fmt, double value, Decimal *p) {
    int count = fmt->exponent;
    int i;
    __num2dec_internal(p, value);
    if (p->digits[0] > 9) return;
    if (count > 32) count = 32;
    __rounddec(p, count);
    while (p->count < count) {
        p->digits[p->count++] = 0;
    }
    p->exponent -= p->count - 1;
    for (i = 0; i < p->count; i++) {
        p->digits[i] += 0x30;
    }
}
