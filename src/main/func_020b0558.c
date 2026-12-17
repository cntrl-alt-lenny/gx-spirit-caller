typedef struct {
    char sign;
    char pad;
    short exponent;
    struct {
        unsigned char length;
        unsigned char text[32];
        unsigned char extra;
    } sig;
} Decimal;

extern void func_020b03fc(Decimal *d, int digits);

void func_020b0558(Decimal *result, const Decimal *x, const Decimal *y)
{
    unsigned long accumulator = 0;
    unsigned char mantissa[64];
    int i = x->sig.length + y->sig.length - 1;
    unsigned char *ip = mantissa + i + 1;
    unsigned char *ep = ip;

    result->sign = 0;

    for (; i > 0; i--) {
        int k = y->sig.length - 1;
        int j = i - k - 1;
        int l;
        int t;
        const unsigned char *jp;
        const unsigned char *kp;

        if (j < 0) {
            j = 0;
            k = i - 1;
        }

        jp = x->sig.text + j;
        kp = y->sig.text + k;
        l = k + 1;
        t = x->sig.length - j;
        if (l > t)
            l = t;

        for (; l > 0; l--, jp++, kp--)
            accumulator += *jp * *kp;

        *--ip = accumulator % 10;
        accumulator /= 10;
    }

    result->exponent = x->exponent + y->exponent;

    if (accumulator) {
        *--ip = accumulator;
        result->exponent++;
    }

    for (i = 0; i < 32 && ip < ep; i++, ip++)
        result->sig.text[i] = *ip;
    result->sig.length = i;

    if (ip < ep) {
        if (*ip < 5)
            return;
        if (*ip == 5) {
            unsigned char *q;
            for (q = ip + 1; q < ep; q++) {
                if (*q != 0)
                    goto round;
            }
            if ((ip[-1] & 1) == 0)
                return;
        }
    round:
        func_020b03fc(result, result->sig.length);
    }
}
