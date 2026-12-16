extern int func_02036590(unsigned int id, int arg);
extern int func_02037208(int a0, int r1, int r2, int r3);
extern void func_ov000_021b1888(void);
extern void func_ov000_021b1910(unsigned value);

int func_ov000_021b2a00(int *p) {
    int id = p[0];

    if (id != -1) {
        switch (id) {
        case 0xc1:
        case 0xc2:
        case 0xc4:
        case 0xc5:
            func_ov000_021b1910(0);
            break;
        case 0xa0:
        case 0xb0:
            func_ov000_021b1888();
            break;
        default:
            func_02037208(id, -1, 0, 1);
            break;
        }
    } else {
        func_02036590(0x8f00001, 0);
        func_ov000_021b1910(0);
        func_ov000_021b1888();
    }
    return 1;
}
