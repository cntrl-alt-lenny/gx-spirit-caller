extern int func_02062e78(void *a0, int mode, void *arg2, int *out);
extern void func_02061364(void *dst, void *src, unsigned int len);
extern int func_02062df8(void *a0);

int func_02062b30(unsigned char *a0, void *data, unsigned char *len) {
    int local;

    if (func_02062e78(a0, 5, len + 7, &local) == 0) {
        return 0;
    }
    if (local != 0) {
        return 1;
    }
    func_02061364(a0 + 0x50, data, (unsigned int)len);
    return func_02062df8(a0) != 0;
}
