/* Store digits as values 0 to 9. A leading N or I marks a special value. */
typedef unsigned long long u64;
typedef struct {
    signed char negative;
    unsigned char unk01;
    short power10;
    unsigned char used, digitBytes[32];
} BaseTen;

typedef union {
    double d;
    u64 bits;
} Double;

extern int __signbitd(double);
extern int __fpclassifyd(double value);
extern double func_020b007c(double, int *eptr);
extern double func_020b0138(double, int);
extern unsigned char __msl_generic_count_bits64(unsigned long long value);
extern void __two_exp(BaseTen *, int);
extern void __ull2dec(BaseTen *buf, u64 value);
extern void __timesdec(BaseTen *product, BaseTen *left, BaseTen *right);
extern u64 _ll_ufrom_d(double);

void __num2dec_internal(BaseTen *out, double value) {
    int exponent;
    Double fraction;
    double normalized;
    BaseTen digits, power;
    signed char sign = __signbitd(value) != 0;
    int shift;
    u64 mantissa;

    if (value == 0.0) {
        out->negative = sign;
        out->power10 = 0;
        out->used = 1;
        out->digitBytes[0] = 0;
        return;
    }
    if (__fpclassifyd(value) <= 2) {
        out->negative = sign;
        out->power10 = 0;
        out->used = 1;
        out->digitBytes[0] = __fpclassifyd(value) == 1 ? 0x4e : 0x49;
        return;
    }
    if (sign) {
        value = 0.0 - value;
    }
    normalized = func_020b007c(value, &exponent);
    fraction.d = normalized;
    mantissa = fraction.bits | 0x10000000000000ULL;
    shift = 53 - __msl_generic_count_bits64((mantissa & -mantissa) - 1);
    __two_exp(&power, exponent - shift);
    __ull2dec(&digits, _ll_ufrom_d(func_020b0138(normalized, shift)));
    __timesdec(out, &digits, &power);
    out->negative = sign;
}
