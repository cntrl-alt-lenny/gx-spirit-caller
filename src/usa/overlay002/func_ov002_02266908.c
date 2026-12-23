extern int func_ov002_021b4040(int, int, int);
extern void func_ov002_021d5a90(int, int, int, int);
extern int func_ov002_021e2fc4(int, int, int);

int func_ov002_02266908(int arg0) {
    int r = func_ov002_021b4040(arg0, 0xb, 0x140c);
    if (r >= 0) {
        func_ov002_021d5a90(arg0, 0xb, 0x140c, 0);
        func_ov002_021e2fc4(((arg0 << 31) & 0x80000000) | 0x0450140c, 0, r);
        return 0;
    }
    return 1;
}
