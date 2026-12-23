extern int func_02036540(unsigned int id, int arg);
extern int func_020371b8(int a0, int r1, int r2, int r3);
extern void func_ov000_021b179c(void);
extern void func_ov000_021b1824(unsigned value);

int func_ov000_021b2914(int *p) {
    int id = p[0];

    if (id != -1) {
        switch (id) {
        case 0xc1:
        case 0xc2:
        case 0xc4:
        case 0xc5:
            func_ov000_021b1824(0);
            break;
        case 0xa0:
        case 0xb0:
            func_ov000_021b179c();
            break;
        default:
            func_020371b8(id, -1, 0, 1);
            break;
        }
    } else {
        func_02036540(0x8f00001, 0);
        func_ov000_021b1824(0);
        func_ov000_021b179c();
    }
    return 1;
}
