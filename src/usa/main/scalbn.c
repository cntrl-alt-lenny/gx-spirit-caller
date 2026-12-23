/* scalbn: x times 2 to the power n (C library, ldexp): take x apart, add n to its exponent
 * and put it together again. */
extern double func_020aff88(double x, int *exponent);
extern double func_020b0044(double x, int n);

double scalbn(double x, int n) {
    int exponent;
    double fraction = func_020aff88(x, &exponent);

    exponent += n;
    return func_020b0044(fraction, exponent);
}
