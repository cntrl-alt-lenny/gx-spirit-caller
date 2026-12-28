/* The double nearest to a decimal of digit characters ('I', 'N' and '0' included): read groups of
 * eight digits, scale by a power of five and the binary exponent, then step one ulp at a time until
 * two neighbouring doubles bracket the decimal and pick the nearer one. */
#include "game/base_ten.h"

typedef unsigned int u32;
typedef unsigned long long u64;

#define DOUBLE_SIGN_BIT 0x8000000000000000ULL
#define DOUBLE_INFINITY_BITS 0x7ff0000000000000ULL
#define DOUBLE_QUIET_NAN_BIT 0x0008000000000000ULL
#define DOUBLE_MAX_BITS 0x7fefffffffffffffULL

extern double Runtime_CopyDoubleSign(double magnitude, double sign);
extern double Runtime_ScaleDoubleByPowerOfTwo(double x, int n);
extern double Runtime_Power(double x, double y);
extern void __str2dec(BaseTen *out, const char *text, int power10);
extern int __equals_dec(const BaseTen *left, const BaseTen *right);
extern int __less_dec(const BaseTen *left, const BaseTen *right);
extern void __minus_dec(BaseTen *difference, const BaseTen *larger, const BaseTen *smaller);
extern void __num2dec_internal(BaseTen *out, double value);
extern int __fpclassifyd(double value);
extern int gFloatInfinity; /* the bits of +infinity as a float */
extern double gDec2NumPowersOfTen[]; /* 1e1..1e8 */
extern char gDec2NumOverflowLimitDigits[];

static inline void DivideBy(double *x, double by) {
    *x = *x / by;
}

static inline void MultiplyBy(double *x, double by) {
    *x = *x * by;
}

double __dec2num(const BaseTen *decimal) {
    if (decimal->used == 0) {
        return Runtime_CopyDoubleSign(0.0, decimal->negative == 0 ? 1.0 : -1.0);
    }
    switch (decimal->digitBytes[0]) {
    case '0':
        return Runtime_CopyDoubleSign(0.0, decimal->negative == 0 ? 1.0 : -1.0);
    case 'I':
        return Runtime_CopyDoubleSign(*(float *)&gFloatInfinity,
                                      decimal->negative == 0 ? 1.0 : -1.0);
        case 'N': {
            double result;
            u64 *bits = (u64 *)& result;

            *bits = DOUBLE_INFINITY_BITS;
            if (decimal->negative) {
                *bits |= DOUBLE_SIGN_BIT;
            }
            *bits |= DOUBLE_QUIET_NAN_BIT;
            return result;
        }
    }
    {
        BaseTen digits = *decimal;
        unsigned char *digit = digits.digitBytes;
        unsigned char *end = digit + digits.used;
        double guess;
        int exponent;

        for (; digit < end; digit++) {
            *digit -= '0';
        }
        /* From the power of the last digit to the power of the first. */
        digits.power10 += digits.used - 1;
        exponent = digits.power10;
        {
            BaseTen largest;

            __str2dec(&largest, gDec2NumOverflowLimitDigits, 308);
            if (__less_dec(&largest, &digits)) {
                return Runtime_CopyDoubleSign(*(float *)&gFloatInfinity,
                                              decimal->negative == 0 ? 1.0 : -1.0);
            }
        }
        digit = digits.digitBytes;
        guess = (u32)*digit++;
        while (digit < end) {
            u32 group = 0;
            int i;
            double product, sum;
            const double *powers = gDec2NumPowersOfTen;
            int count = (int)(end - digit) % 8;

            if (count == 0) {
                count = 8;
            }
            for (i = 0; i < count; i++, digit++) {
                group = group * 10 + *digit;
            }
            product = guess * powers[count - 1];
            sum = product + group;
            /* The double has no room for more digits. */
            if (group != 0 && product == sum) {
                break;
            }
            guess = sum;
            exponent -= count;
        }
        if (exponent < 0) {
            DivideBy(&guess, Runtime_Power(5.0, -exponent));
        } else {
            MultiplyBy(&guess, Runtime_Power(5.0, exponent));
        }
        guess = Runtime_ScaleDoubleByPowerOfTwo(guess, exponent);
        if (__fpclassifyd(guess) == FPCLASS_INFINITE) {
            *(u64 *)& guess = DOUBLE_MAX_BITS;
        }
        {
            BaseTen low, high, lowDiff, highDiff;
            double next;
            u64 *bits = (u64 *)& next;
            int guessedLow = 0;

            __num2dec_internal(&low, guess);
            if (!__equals_dec(&low, &digits)) {
                if (__less_dec(&low, &digits)) {
                    guessedLow = 1;
                }
                next = guess;
                while (1) {
                    if (guessedLow) {
                        ++* bits;
                        switch (__fpclassifyd(next)) {
                        case FPCLASS_INFINITE:
                            goto done;
                        }
                    } else {
                        --* bits;
                    }
                    __num2dec_internal(&high, next);
                    if (guessedLow && !__less_dec(&high, &digits)) {
                        /* low and high now bracket the decimal */
                    } else if (!guessedLow && !__less_dec(&digits, &high)) {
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
                    __minus_dec(&lowDiff, &digits, &low);
                    __minus_dec(&highDiff, &high, &digits);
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
        if (digits.negative) {
            guess = 0.0 - guess;
        }
        return guess;
    }
}
