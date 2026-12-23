extern int data_ov004_02293c2c;
extern int func_0209e4f8(void);
extern void func_ov004_021ff92c(int *handle);

void func_ov004_021f7f0c(void) {
    if (data_ov004_02293c2c == 0) {
        return;
    }
    while (func_0209e4f8() != 0x8000) {
    }
    func_ov004_021ff92c(&data_ov004_02293c2c);
}
