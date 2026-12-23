extern int _s32_div_f(int a, int b);

int func_02022a80(int a, int b, int *p, int *q, int *out) {
    int d = b - a;
    out[0] = _s32_div_f(p[0] * d + q[0] * a, b);
    out[1] = _s32_div_f(p[1] * d + q[1] * a, b);
    out[2] = _s32_div_f(p[2] * d + q[2] * a, b);
    return 1;
}
