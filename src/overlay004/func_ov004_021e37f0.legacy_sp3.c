extern unsigned char data_ov004_02293acc;
extern void func_ov004_021feff8(int);

int func_ov004_021e37f0(void) {
    if (data_ov004_02293acc == 0) {
        return 0;
    }
    func_ov004_021feff8(1);
    data_ov004_02293acc = 0;
    return 1;
}
