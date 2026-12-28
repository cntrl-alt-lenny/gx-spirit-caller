/* A double in decimal, as at most 32 digits 0 to 9, rounded when it needs more: its mantissa
 * without the trailing zero bits, times a power of two. A first digit 'N' or 'I' marks NaN or
 * infinity. */
#include "game/base_ten.h"

typedef unsigned long long u64;

typedef union {
    double d;
    u64 bits;
} Double;

extern int __signbitd(double x);
extern int __fpclassifyd(double value);
extern double Runtime_SplitDoubleExponent(double x, int *eptr);
extern double Runtime_ScaleDoubleByPowerOfTwo(double x, int n);
extern unsigned char __msl_generic_count_bits64(u64 value);
extern void __two_exp(BaseTen *out, int exponent);
extern void __ull2dec(BaseTen *out, u64 value);
extern void __timesdec(BaseTen *product, const BaseTen *left, const BaseTen *right);

void __num2dec_internal(BaseTen *out, double value) {
    int exponent;
    Double fraction;
    double normalized;
    BaseTen digits, power;
    signed char sign = __signbitd(value) != 0;
    int significantBits;
    u64 mantissa;

    if (value == 0.0) {
        out->negative = sign;
        out->power10 = 0;
        out->used = 1;
        out->digitBytes[0] = 0;
        return;
    }
    if (__fpclassifyd(value) <= FPCLASS_INFINITE) {
        out->negative = sign;
        out->power10 = 0;
        out->used = 1;
        out->digitBytes[0] = __fpclassifyd(value) == FPCLASS_NAN ? 'N' : 'I';
        return;
    }
    if (sign) {
        value = 0.0 - value;
    }
    normalized = Runtime_SplitDoubleExponent(value, &exponent);
    fraction.d = normalized;
    mantissa = fraction.bits | 0x10000000000000ULL;
    /* 53 less the number of trailing zero bits. */
    significantBits = 53 - __msl_generic_count_bits64((mantissa & -mantissa) - 1);
    __two_exp(&power, exponent - significantBits);
    __ull2dec(&digits, (u64)Runtime_ScaleDoubleByPowerOfTwo(normalized, significantBits));
    __timesdec(out, &digits, &power);
    out->negative = sign;
}
