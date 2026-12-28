/* Runtime_Power: pow. */

extern double __ieee754_pow(double x, double y);

double Runtime_Power(double x, double y) {
    return __ieee754_pow(x, y);
}
