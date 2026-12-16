extern int func_02037208(int a0, int r1, int r2, int r3);
extern void func_ov000_021b18c8(int id);
extern void func_ov000_021b1910(unsigned value);

int func_ov000_021b2984(int *arg) {
    int id = *arg;

    switch (id) {
    case 0xc1:
    case 0xc2:
        func_ov000_021b1910(1);
        break;
    case 0xc4:
    case 0xc5:
        func_ov000_021b1910(2);
        break;
    case 0xa0:
    case 0xb0:
        func_ov000_021b18c8(id);
        break;
    default:
        func_02037208(id, -1, 0, 1);
        break;
    }
    return 1;
}
