/* func_020b0f60: convert a double to its exact decimal digits (C library,
 * __num2dec). */
typedef unsigned long long u64;
typedef struct { signed char sign; unsigned char pad; short exponent; unsigned char count, digits[32]; } Decimal;
typedef union { double d; u64 bits; } Double;
extern int func_020b1840(double);
extern int func_020b1854(double value);
extern double func_020b007c(double, int *);
extern double func_020b0138(double, int);
extern unsigned char func_020b17ac(unsigned long long value);
extern void func_020b0778(Decimal *, int);
extern void func_020b048c(Decimal *, u64);
extern void func_020b0558(Decimal *, Decimal *, Decimal *);
extern u64 func_020b1d80(double);
void func_020b0f60(Decimal *out, double value) {
    int exponent;
    Double fraction;
    double normalized;
    Decimal digits, power;
    signed char sign = func_020b1840(value) != 0;
    int shift;
    u64 mantissa;
    if (value == 0.0) {
        out->sign = sign;
        out->exponent = 0;
        out->count = 1;
        out->digits[0] = 0;
        return;
    }
    if (func_020b1854(value) <= 2) {
        out->sign = sign;
        out->exponent = 0;
        out->count = 1;
        out->digits[0] = func_020b1854(value) == 1 ? 0x4e : 0x49;
        return;
    }
    if (sign) value = 0.0 - value;
    normalized = func_020b007c(value, &exponent);
    fraction.d = normalized;
    mantissa = fraction.bits | 0x10000000000000ULL;
    shift = 53 - func_020b17ac((mantissa & -mantissa) - 1);
    func_020b0778(&power, exponent - shift);
    func_020b048c(&digits, func_020b1d80(func_020b0138(normalized, shift)));
    func_020b0558(out, &digits, &power);
    out->sign = sign;
}
