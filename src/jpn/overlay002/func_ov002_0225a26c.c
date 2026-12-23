extern int func_ov002_021be1f8(int, int, int);
extern int func_ov002_021b3dec(int, int, int);
extern int func_ov002_021baf88(int);
extern int func_ov002_021babc8(int, int, int);
extern int func_ov002_021b3f74(int, int, int, int);
extern int func_ov002_021b306c(int, int, int);
extern int func_ov002_021b34bc(int, int);
extern int func_ov002_021c1c48(int, int, int);
extern char data_ov002_022cf0c8[];

int func_ov002_0225a26c(int a, int b) {
    int other;
    if (func_ov002_021be1f8(a, b, 0) == 0) return 1;
    if (func_ov002_021b3dec(a, 0xb, 0x15ff) != 0) return 0;
    if (func_ov002_021b3dec(a, 0xb, 0x14a6) != 0) return 0;
    if (func_ov002_021b3dec(a, 0xb, 0x1669) != 0) return 0;
    if (func_ov002_021baf88(0x1443) != 0) return 0;
    if (func_ov002_021babc8(a, b, 0x16bf) != 0) return 0;
    if (func_ov002_021babc8(a, b, 0x1a79) != 0) {
        if (*(int *)(data_ov002_022cf0c8 + (a & 1) * 0x868 + b * 0x14) != 0) return 0;
    }
    if (func_ov002_021b3f74(a, b, 0x16cb, 4) != 0) return 0;
    other = 1 - a;
    if (func_ov002_021b3dec(other, 0xb, 0x177a) != 0) return 0;
    if (func_ov002_021b306c(a, b, 0x1561) != 0) return 0;
    if (func_ov002_021b306c(a, b, 0x1852) != 0) return 0;
    if (func_ov002_021b34bc(other, 0x1318) != 0) {
        if (func_ov002_021c1c48(a, b, 1) == 0) return 0;
    }
    return 1;
}
