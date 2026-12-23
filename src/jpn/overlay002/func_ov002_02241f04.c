typedef unsigned short u16;

struct S02241fec {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int data_ov002_022ce1a8[];
extern int data_ov002_022cd664[];
extern int data_ov002_022d008c[];

extern int func_ov002_021b4040(int a, int b, int c);
extern int func_ov002_021b939c(void);
extern void func_ov002_0223d9e0(void *self, unsigned short val);
extern void func_ov002_021d5a90(int a, int b, int c, int d);
extern int func_ov002_021ae3dc(int a, int b);

int func_ov002_02241f04(struct S02241fec *self) {
    int idx;
    switch (data_ov002_022ce1a8[0x16e]) {
    case 0:
        idx = func_ov002_021b4040(self->bit0, 0xb, 0x1415);
        if (idx >= 0) {
            func_ov002_021b939c();
            func_ov002_0223d9e0(self, (unsigned short)idx);
            func_ov002_021d5a90(self->bit0, 0xb, self->f0, 0);
        } else {
            return -1;
        }
        if (data_ov002_022cd664[self->bit0] == 1)
            data_ov002_022d008c[0x351] = 1;
        else
            func_ov002_021ae3dc(0x35, idx);
        data_ov002_022ce1a8[0x16e]++;
        return 0;
    case 1:
        if (data_ov002_022d008c[0x351] != 0)
            return 1;
        return -1;
    default:
        return 1;
    }
}
