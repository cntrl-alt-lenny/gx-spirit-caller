/* func_020b0138: scalbn from the C library: x times 2 to the power n. */
extern int func_020b1854(double value);
extern double func_020b0034(double magnitude, double sign);
extern double func_020b1e88(double a, double b);

double func_020b0138(double x, int n)
{
    int k;
    int hx;
    unsigned int lx;

    if (func_020b1854(x) <= 2 || x == 0.0) return x;
    hx = ((int *)&x)[1];
    lx = ((int *)&x)[0];
    k = (hx & 0x7ff00000) >> 20;
    if (k == 0) {
        if ((lx | (hx & 0x7fffffff)) == 0) return x;
        x = func_020b1e88(x, 18014398509481984.0);
        hx = ((int *)&x)[1];
        k = ((hx & 0x7ff00000) >> 20) - 54;
        if (n < -50000) return func_020b1e88(1.0e-300, x);
    }
    if (k == 0x7ff) return x + x;
    k = k + n;
    if (k > 0x7fe) return func_020b1e88(1.0e300, func_020b0034(1.0e300, x));
    if (k > 0) {
        ((int *)&x)[1] = (hx & 0x800fffff) | (k << 20);
        return x;
    }
    if (k <= -54) {
        if (n > 50000) return func_020b1e88(1.0e300, func_020b0034(1.0e300, x));
        return func_020b1e88(1.0e-300, func_020b0034(1.0e-300, x));
    }
    ((int *)&x)[1] = (hx & 0x800fffff) | ((k + 54) << 20);
    return func_020b1e88(5.55111512312578270212e-17, x);
}
