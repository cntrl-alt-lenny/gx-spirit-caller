extern char data_020fe470[];
extern void func_0203f540(void *in, unsigned char *out);
extern int func_020a734c(void *a, void *b, int n);
extern void func_02094688(void *src, void *dst, int n);

void func_0203f67c(void *in, void *out) {
    unsigned char buf[0x18];

    func_0203f540(in, buf);
    if (func_020a734c(buf, data_020fe470, 8) != 0) {
        return;
    }
    func_02094688(buf + 8, out, 10);
}
