typedef unsigned short u16;
struct S0220919c { u16 f0; u16 bit0:1; u16 idx:5; u16 rest:10; };
extern int func_ov002_021bbe70(int a);
extern int func_ov002_021bc538(int a);
extern int func_ov002_021c22cc(int a, int b);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_021ca310(int a, int b);
int func_ov002_022090ac(struct S0220919c *self) {
    if (!func_ov002_021c22cc(self->bit0, self->idx)) return 0;
    if (!func_ov002_021ca1d8(self->bit0)) return 0;
    if (!func_ov002_021ca310(self->bit0, 0x1815)) return 0;
    if (func_ov002_021bbe70(1 - self->bit0)) {
        int a = func_ov002_021bbe70(1 - self->bit0);
        int b = func_ov002_021bc538(self->bit0);
        return a <= b + 1;
    }
    return 0;
}
