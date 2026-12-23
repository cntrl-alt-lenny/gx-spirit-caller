/* __num2dec_internal: convert a double to its exact decimal digits (C library,
 * __num2dec). */
typedef unsigned long long u64;
typedef struct { signed char sign; unsigned char pad; short exponent; unsigned char count, digits[32]; } Decimal;
typedef union { double d; u64 bits; } Double;
extern int __signbitd(double);
extern int __fpclassifyd(double value);
extern double func_020b007c(double, int *);
extern double func_020b0138(double, int);
extern unsigned char __msl_generic_count_bits64(unsigned long long value);
extern void __two_exp(Decimal *, int);
extern void __ull2dec(Decimal *, u64);
extern void __timesdec(Decimal *, Decimal *, Decimal *);
extern u64 _ll_ufrom_d(double);
void __num2dec_internal(Decimal *out, double value) {
    int exponent;
    Double fraction;
    double normalized;
    Decimal digits, power;
    signed char sign = __signbitd(value) != 0;
    int shift;
    u64 mantissa;
    if (value == 0.0) {
        out->sign = sign;
        out->exponent = 0;
        out->count = 1;
        out->digits[0] = 0;
        return;
    }
    if (__fpclassifyd(value) <= 2) {
        out->sign = sign;
        out->exponent = 0;
        out->count = 1;
        out->digits[0] = __fpclassifyd(value) == 1 ? 0x4e : 0x49;
        return;
    }
    if (sign) value = 0.0 - value;
    normalized = func_020b007c(value, &exponent);
    fraction.d = normalized;
    mantissa = fraction.bits | 0x10000000000000ULL;
    shift = 53 - __msl_generic_count_bits64((mantissa & -mantissa) - 1);
    __two_exp(&power, exponent - shift);
    __ull2dec(&digits, _ll_ufrom_d(func_020b0138(normalized, shift)));
    __timesdec(out, &digits, &power);
    out->sign = sign;
}
