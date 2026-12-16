extern int func_0201e964(int mode, int h2c, void *cfg, int z3, int s0, int s1, int s2, int s3, int s4, int s5, int s6, int s7);
extern char data_021040ac[];
typedef struct { int v[8]; } Table;
extern const Table data_ov017_021b7f3c;
#define I(o) (*(int *)(self + (o)))
#define H(o) (*(unsigned short *)(self + (o)))
#define B(o) (*(unsigned char *)(self + (o)))
#define HANDLE(o) (*(int *)(*(char **)(self + (o)) + 0x2c))
int func_ov017_021b7010(char *self) {
    int pos[2];
    int delta = 0;
    int x, y;
    if (I(0x1dc) == I(0x1e4)) I(0x1e8) = 0;
    else { delta = I(0x1e4) - I(0x1dc); I(0x1e8)++; }
    x = I(0x1dc) + delta * I(0x1e8) / 10;
    y = I(0x1e0);
    pos[0] = x << 12;
    pos[1] = y << 12;
    if (!(H(0x1d8) & 4)) {
        func_0201e964(1, HANDLE(8), pos, 0, 0, 0, 0, 3, 0, 0, 0, 0);
        func_0201e964(1, HANDLE(8) + 8, pos, 0, 0, 0, 4, 3, 0, 0, 0, 0);
        func_0201e964(1, HANDLE(0x64), pos, 0, 0, 0, 1, 3, 0x6000, 0x200, 0, 0);
        func_0201e964(1, HANDLE(0xc0), pos, 0, 0, 0, 3, 3, 0xa000, 0x400, 0, 0);
        if (!(H(0x1d8) & 8) && B(0x1ce) != 6 && B(0x1ce) != 11) {
            func_0201e964(1, HANDLE(0x11c), pos, 0, 0, 0, 2, 3, 0x12000, 0x600, 0, 0);
        }
    }
    if (x == I(0x1e4)) I(0x1dc) = I(0x1e4);
    delta = 0;
    if (I(0x1ec) == I(0x1f4)) I(0x1f8) = 0;
    else { delta = I(0x1f4) - I(0x1ec); I(0x1f8)++; }
    x = I(0x1ec) + delta * I(0x1f8) / 10;
    y = I(0x1f0);
    {
        int phase = (*(int *)(data_021040ac + 0x38) >> 3) & 7;
        Table table = data_ov017_021b7f3c;
        y += table.v[phase];
        pos[0] = x << 12;
        pos[1] = y << 12;
        if (!(H(0x1d8) & 0x10) && H(0x1d0) != 0) {
            func_0201e964(1, HANDLE(0x178), pos, 0, 0, 0, 5, 3, 0x16000, 0x800, 0, 0);
        }
    }
    if (x == I(0x1f4)) I(0x1ec) = I(0x1f4);
    H(0x1da) = H(0x1d8);
    H(0x1d8) = 0;
    return 1;
}
