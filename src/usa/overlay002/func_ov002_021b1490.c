extern void func_ov002_0229cc60(void *dst, void *src, int n);
extern int func_ov002_0229cc0c(void *a, int b);
extern void func_ov002_021b13a8(int a, int b);

void func_ov002_021b1490(int a, int b, void *c, int n) {
    unsigned short buf[128];
    int i = 0;
    buf[i++] = a;
    if (b != -1) {
        buf[i++] = b;
    }
    if (n > 0) {
        func_ov002_0229cc60(&buf[i], c, n);
        i += (unsigned)(n + 1) >> 1;
    }
    func_ov002_021b13a8(a, 1);
    func_ov002_0229cc0c(buf, i * 2);
}
