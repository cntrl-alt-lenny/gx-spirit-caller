extern char data_02103fcc[];
extern int data_02104b88[];
extern char data_02104e6c[];
extern void func_ov003_021cd4ec(int, int, int, int, int, int, int);
extern int func_ov003_021ccd1c(int dummy, int sel);
void func_ov003_021cd2e4(int base, int side) {
    unsigned value;
    int idx = *(int *)(data_02103fcc + 0xc3c) ^ side;
    if (data_02104b88[idx] == 0) {
        if (side != 0) value = *(unsigned *)(data_02103fcc + 0xba8);
        else value = *(unsigned *)(data_02104e6c + 0xa64);
        func_ov003_021cd4ec(base, side, 0, 0, 0, 0, 3);
        func_ov003_021cd4ec(base, side, 0, 0, 1, 4, 3);
        func_ov003_021cd4ec(base, side, 1, 0, 0, 1, 3);
        func_ov003_021cd4ec(base, side, 2, 0, 0, 3, 3);
        if (((value & 0x7c00) >> 10) != 6 && ((value & 0x7c00) >> 10) != 11)
            func_ov003_021cd4ec(base, side, 3, 0, 0, 2, 3);
        if ((value & 0x1f00000) >> 20)
            func_ov003_021cd4ec(base, side, 4, 0, 0, 5, 3);
    } else {
        func_ov003_021cd4ec(base, side, 0, 0, 0, 3, 3);
        func_ov003_021cd4ec(base, side, 0, 1, 0, 2, 3);
        func_ov003_021cd4ec(base, side, 0, 2, 0, 2, 3);
        if (func_ov003_021ccd1c(base, data_02104b88[idx]))
            func_ov003_021cd4ec(base, side, 4, 0, 0, 5, 3);
    }
}
