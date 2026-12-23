
int func_02022af4(int a, int b, int unused, int *q, int *out) {
    int d = b - a;
    out[0] = q[0] * d / b;
    out[1] = q[1] * d / b;
    out[2] = q[2] * d / b;
    if (d & 2) {
        out[0] = -out[0];
        out[1] = -out[1];
        out[2] = -out[2];
    }
    return 1;
}
