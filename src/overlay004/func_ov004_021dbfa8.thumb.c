#pragma thumb on
void func_ov004_021dbfa8(signed char *key, unsigned char *buf, int len) {
    int n = len / 2;
    int i;
    for (i = 0; i < n; i++)
        buf[n + i] ^= key[i];
}
