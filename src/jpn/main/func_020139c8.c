extern int func_020190f0(void);
extern void func_02019108(int v);

void func_020139c8(int x) {
    int base = func_020190f0();
    int v = (x * 255) / 255 + base;

    if (v > 255) {
        v = 255;
    }
    func_02019108(v);
}
