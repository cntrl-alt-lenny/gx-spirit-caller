struct Ov000V3 { int x, y, z; };
extern char data_ov012_021cc6a0[];
extern struct Ov000V3 func_ov000_021b37f8(int, int);
extern void func_ov000_021aaa20(struct Ov000V3 a, struct Ov000V3 b);
int func_ov012_021c9da0(unsigned short *p) {
    struct Ov000V3 b = func_ov000_021b37f8(*(int *)(data_ov012_021cc6a0 + 0x524), 0x1000 - *p);
    struct Ov000V3 a = {0, 0, 0};
    func_ov000_021aaa20(a, b);
    --*p;
    return 1;
}
