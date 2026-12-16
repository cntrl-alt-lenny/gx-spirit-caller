extern int func_ov000_021af47c(void);
extern void func_ov000_021af5e0(int index, int side);

int func_ov000_021b27f8(int *p) {
    if (func_ov000_021af47c())
        return 0;
    func_ov000_021af5e0(p[0], p[1]);
    return 1;
}
