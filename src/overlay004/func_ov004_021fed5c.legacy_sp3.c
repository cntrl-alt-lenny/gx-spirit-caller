extern void *func_ov004_021ff97c(int size, int arg1);
extern void func_0208e2f4(int reg, int a, int b);
extern void *data_ov004_02293c80;

void func_ov004_021fed5c(void) {
    data_ov004_02293c80 = func_ov004_021ff97c(0x18, 4);
    func_0208e2f4(0x04000050, 0x3f, 0x10);
    func_0208e2f4(0x04001050, 0x3f, 0x10);
}
