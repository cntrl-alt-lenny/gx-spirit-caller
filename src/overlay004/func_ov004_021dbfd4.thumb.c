#pragma thumb on
void func_ov004_021dbfd4(int arg0, signed char *buf, int arg2, signed char *key, int arg4) {
    int n = arg2 / 2;
    int ki = arg0 % arg4;
    int i;
    for (i = 0; i < n; i++) {
        buf[i] = i;
        buf[i] = buf[i] ^ key[ki++];
        if (ki >= arg4) ki = 0;
    }
}
