
int Vector_Interpolate(int a, int b, int *p, int *q, int *out) {
    int d = b - a;
    out[0] = (p[0] * d + q[0] * a) / b;
    out[1] = (p[1] * d + q[1] * a) / b;
    out[2] = (p[2] * d + q[2] * a) / b;
    return 1;
}
