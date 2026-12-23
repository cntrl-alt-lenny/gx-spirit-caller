#pragma thumb on
extern int _s32_div_f(int a, int b);
void func_ov004_021dbfa8(signed char *key, unsigned char *buf, int len) {
    int n = _s32_div_f(len, 2);
    int i;
    for (i = 0; i < n; i++)
        buf[n + i] ^= key[i];
}
