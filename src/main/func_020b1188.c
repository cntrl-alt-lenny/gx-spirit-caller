/* Decimal string record -> double: parse digits in groups of eight, scale by a
 * power of five and the binary exponent, then step one ulp at a time until the
 * two neighbouring doubles bracket the decimal and pick the nearer one. */
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct Decimal {
    signed char sign;
    u8 pad1;
    short exp;
    u8 len;
    u8 digits[32];
} Decimal;

extern double func_020b0034(double x, double sign);
extern double func_020b0138(double x, int exp);
/* Tail-call thunk to the power function; it forwards both doubles untouched. */
extern double func_020b0384(double base, double exp);
extern void func_020b06dc(Decimal *d, const char *s, int exp);
extern int func_020b0afc(Decimal *a, Decimal *b);
extern int func_020b0bdc(Decimal *a, Decimal *b);
extern void func_020b0cbc(Decimal *out, Decimal *a, Decimal *b);
extern void func_020b0f60(Decimal *d, double x);
extern int func_020b1854(double x);
extern double _dadd(double a, double b);
extern double func_020b1e0c(int x);
extern double func_020b1e4c(unsigned int x);
extern double func_020b1e88(double a, double b);
extern double _dsub(double a, double b);
extern double func_020b30e4(float x);
extern double func_020b3c78(double a, double b);

extern float data_02102834;
extern double data_02102b08[]; /* 1e1..1e8 */
extern char data_02102c1c[];

static inline void DivideBy(double *x, double by) {
    *x = func_020b3c78(*x, by);
}

static inline void MultiplyBy(double *x, double by) {
    *x = func_020b1e88(*x, by);
}

double func_020b1188(Decimal *d) {
    if (d->len == 0) {
        return func_020b0034(0.0, d->sign == 0 ? 1.0 : -1.0);
    }

    switch (d->digits[0]) {
    case '0':
        return func_020b0034(0.0, d->sign == 0 ? 1.0 : -1.0);
    case 'I':
        return func_020b0034(func_020b30e4(data_02102834), d->sign == 0 ? 1.0 : -1.0);
    case 'N': {
        double result;
        u64 *bits = (u64 *)&result;
        *bits = 0x7ff0000000000000ULL;
        if (d->sign) {
            *bits |= 0x8000000000000000ULL;
        }
        *bits |= 0x0008000000000000ULL;
        return result;
    }
    }

    {
        Decimal dec = *d;
        u8 *i = dec.digits;
        u8 *end = i + dec.len;
        double guess;
        int exponent;

        for (; i < end; i++) {
            *i -= '0';
        }
        dec.exp += dec.len - 1;
        exponent = dec.exp;

        {
            Decimal max;
            func_020b06dc(&max, data_02102c1c, 0x134);
            if (func_020b0bdc(&max, &dec)) {
                return func_020b0034(func_020b30e4(data_02102834), d->sign == 0 ? 1.0 : -1.0);
            }
        }

        i = dec.digits;
        guess = func_020b1e4c(*i++);

        while (i < end) {
            u32 value = 0;
            int j;
            double product, sum;
            const double *powers = data_02102b08;
            int count = (int)(end - i) % 8;

            if (count == 0) {
                count = 8;
            }
            for (j = 0; j < count; j++, i++) {
                value = value * 10 + *i;
            }
            product = func_020b1e88(guess, powers[count - 1]);
            sum = _dadd(product, func_020b1e4c(value));
            if (value != 0 && product == sum) {
                break;
            }
            guess = sum;
            exponent -= count;
        }

        if (exponent < 0) {
            DivideBy(&guess, func_020b0384(5.0, func_020b1e0c(-exponent)));
        } else {
            MultiplyBy(&guess, func_020b0384(5.0, func_020b1e0c(exponent)));
        }
        guess = func_020b0138(guess, exponent);
        if (func_020b1854(guess) == 2) {
            *(u64 *)&guess = 0x7fefffffffffffffULL;
        }

        {
            Decimal low, high, lowDiff, highDiff;
            double next;
            u64 *bits = (u64 *)&next;
            int guessedLow = 0;

            func_020b0f60(&low, guess);
            if (!func_020b0afc(&low, &dec)) {
                if (func_020b0bdc(&low, &dec)) {
                    guessedLow = 1;
                }
                next = guess;

                while (1) {
                    if (guessedLow) {
                        ++*bits;
                        switch (func_020b1854(next)) {
                        case 2:
                            goto done;
                        }
                    } else {
                        --*bits;
                    }
                    func_020b0f60(&high, next);
                    if (guessedLow && !func_020b0bdc(&high, &dec)) {
                        /* low and high now bracket the decimal */
                    } else if (!guessedLow && !func_020b0bdc(&dec, &high)) {
                        double swap;
                        lowDiff = low;
                        low = high;
                        high = lowDiff;
                        swap = guess;
                        guess = next;
                        next = swap;
                    } else {
                        low = high;
                        guess = next;
                        continue;
                    }

                    func_020b0cbc(&lowDiff, &dec, &low);
                    func_020b0cbc(&highDiff, &high, &dec);
                    if (func_020b0afc(&lowDiff, &highDiff)) {
                        if (*(u64 *)&guess & 1) {
                            guess = next;
                        }
                    } else if (!func_020b0bdc(&lowDiff, &highDiff)) {
                        guess = next;
                    }
                    break;
                }
            }
        }

    done:
        if (dec.sign) {
            guess = _dsub(0.0, guess);
        }
        return guess;
    }
}
