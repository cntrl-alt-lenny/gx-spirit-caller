extern int func_020371b8(int a0, int r1, int r2, int r3);
extern void func_ov000_021b17dc(int id);
extern void func_ov000_021b1824(unsigned value);

int func_ov000_021b2898(int *arg) {
    int id = *arg;

    switch (id) {
    case 0xc1:
    case 0xc2:
        func_ov000_021b1824(1);
        break;
    case 0xc4:
    case 0xc5:
        func_ov000_021b1824(2);
        break;
    case 0xa0:
    case 0xb0:
        func_ov000_021b17dc(id);
        break;
    default:
        func_020371b8(id, -1, 0, 1);
        break;
    }
    return 1;
}
