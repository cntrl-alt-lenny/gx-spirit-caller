/* Read groups of eight digits, scale by a
 * power of five and the binary exponent, then step one ulp at a time until the
 * two neighbouring doubles bracket the decimal and pick the nearer one. */
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct BaseTen {
    signed char negative;
    u8 unk01;
    short power10;
    u8 used;
    u8 digitBytes[32];
} BaseTen;

extern double func_020b0034(double x, double sign);
extern double func_020b0138(double x, int exp);
extern double func_020b0384(double base, double exp);
extern void __str2dec(BaseTen *d, const char *s, int exp);
extern int __equals_dec(BaseTen *left, BaseTen *right);
extern int __less_dec(BaseTen *left, BaseTen *right);
extern void __minus_dec(BaseTen *difference, BaseTen *larger, BaseTen *smaller);
extern void __num2dec_internal(BaseTen *out, double value);
extern int __fpclassifyd(double value);
extern double _dadd(double a, double b);
extern double _dflt(int x);
extern double _dfltu(unsigned int x);
extern double _dmul(double a, double b);
extern double _dsub(double a, double b);
extern double _f2d(float x);
extern double _ddiv(double a, double b);
extern float data_02102834;
extern double data_02102b08[]; /* 1e1..1e8 */
extern char data_02102c1c[];

static inline void DivideBy(double *x, double by) {
    *x = _ddiv(*x, by);
}

static inline void MultiplyBy(double *x, double by) {
    *x = _dmul(*x, by);
}

double __dec2num(BaseTen *d) {
    if (d->used == 0) {
        return func_020b0034(0.0, d->negative == 0 ? 1.0 : -1.0);
    }
    switch (d->digitBytes[0]) {
    case '0':
        return func_020b0034(0.0, d->negative == 0 ? 1.0 : -1.0);
    case 'I':
        return func_020b0034(_f2d(data_02102834), d->negative == 0 ? 1.0 : -1.0);
        case 'N': {
            double result;
            u64 *bits = (u64 *)& result;

            *bits = 0x7ff0000000000000ULL;
            if (d->negative) {
                *bits |= 0x8000000000000000ULL;
            }
            *bits |= 0x0008000000000000ULL;
            return result;
        }
    }
    {
        BaseTen dec = *d;
        u8 *i = dec.digitBytes;
        u8 *end = i + dec.used;
        double guess;
        int exponent;

        for (; i < end; i++) {
            *i -= '0';
        }
        dec.power10 += dec.used - 1;
        exponent = dec.power10;
        {
            BaseTen max;

            __str2dec(&max, data_02102c1c, 0x134);
            if (__less_dec(&max, &dec)) {
                return func_020b0034(_f2d(data_02102834), d->negative == 0 ? 1.0 : -1.0);
            }
        }
        i = dec.digitBytes;
        guess = _dfltu(*i++);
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
            product = _dmul(guess, powers[count - 1]);
            sum = _dadd(product, _dfltu(value));
            if (value != 0 && product == sum) {
                break;
            }
            guess = sum;
            exponent -= count;
        }
        if (exponent < 0) {
            DivideBy(&guess, func_020b0384(5.0, _dflt(-exponent)));
        } else {
            MultiplyBy(&guess, func_020b0384(5.0, _dflt(exponent)));
        }
        guess = func_020b0138(guess, exponent);
        if (__fpclassifyd(guess) == 2) {
            *(u64 *)& guess = 0x7fefffffffffffffULL;
        }
        {
            BaseTen low, high, lowDiff, highDiff;
            double next;
            u64 *bits = (u64 *)& next;
            int guessedLow = 0;

            __num2dec_internal(&low, guess);
            if (!__equals_dec(&low, &dec)) {
                if (__less_dec(&low, &dec)) {
                    guessedLow = 1;
                }
                next = guess;
                while (1) {
                    if (guessedLow) {
                        ++* bits;
                        switch (__fpclassifyd(next)) {
                        case 2:
                            goto done;
                        }
                    } else {
                        --* bits;
                    }
                    __num2dec_internal(&high, next);
                    if (guessedLow && !__less_dec(&high, &dec)) {
                        /* low and high now bracket the decimal */
                    } else if (!guessedLow && !__less_dec(&dec, &high)) {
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
                    __minus_dec(&lowDiff, &dec, &low);
                    __minus_dec(&highDiff, &high, &dec);
                    if (__equals_dec(&lowDiff, &highDiff)) {
                        if (*(u64 *)& guess & 1) {
                            guess = next;
                        }
                    } else if (!__less_dec(&lowDiff, &highDiff)) {
                        guess = next;
                    }
                    break;
                }
            }
        }
    done:
        if (dec.negative) {
            guess = _dsub(0.0, guess);
        }
        return guess;
    }
}
