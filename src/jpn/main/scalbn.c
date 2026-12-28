/* scalbn: x times 2 to the power n (C library, ldexp): take x apart, add n to its exponent
 * and put it together again. */
extern double Runtime_SplitDoubleExponent(double x, int *eptr);
extern double Runtime_ScaleDoubleByPowerOfTwo(double x, int n);

double scalbn(double x, int n) {
    int exponent;
    double fraction = Runtime_SplitDoubleExponent(x, &exponent);

    exponent += n;
    return Runtime_ScaleDoubleByPowerOfTwo(fraction, exponent);
}
