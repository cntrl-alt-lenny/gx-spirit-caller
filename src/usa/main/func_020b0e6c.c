/* func_020b0e6c: convert a double to its exact decimal digits (C library,
 * __num2dec). */
typedef unsigned long long u64;
typedef struct { signed char sign; unsigned char pad; short exponent; unsigned char count, digits[32]; } Decimal;
typedef union { double d; u64 bits; } Double;
extern int func_020b174c(double);
extern int func_020b1760(double value);
extern double func_020aff88(double, int *);
extern double func_020b0044(double, int);
extern unsigned char func_020b16b8(unsigned long long value);
extern void func_020b0684(Decimal *, int);
extern void func_020b0398(Decimal *, u64);
extern void func_020b0464(Decimal *, Decimal *, Decimal *);
extern u64 _ll_ufrom_d(double);
void func_020b0e6c(Decimal *out, double value) {
    int exponent;
    Double fraction;
    double normalized;
    Decimal digits, power;
    signed char sign = func_020b174c(value) != 0;
    int shift;
    u64 mantissa;
    if (value == 0.0) {
        out->sign = sign;
        out->exponent = 0;
        out->count = 1;
        out->digits[0] = 0;
        return;
    }
    if (func_020b1760(value) <= 2) {
        out->sign = sign;
        out->exponent = 0;
        out->count = 1;
        out->digits[0] = func_020b1760(value) == 1 ? 0x4e : 0x49;
        return;
    }
    if (sign) value = 0.0 - value;
    normalized = func_020aff88(value, &exponent);
    fraction.d = normalized;
    mantissa = fraction.bits | 0x10000000000000ULL;
    shift = 53 - func_020b16b8((mantissa & -mantissa) - 1);
    func_020b0684(&power, exponent - shift);
    func_020b0398(&digits, _ll_ufrom_d(func_020b0044(normalized, shift)));
    func_020b0464(out, &digits, &power);
    out->sign = sign;
}
