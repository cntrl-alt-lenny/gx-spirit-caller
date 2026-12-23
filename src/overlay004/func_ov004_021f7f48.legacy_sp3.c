extern int data_ov004_02293c2c;
extern void *func_ov004_021ff97c(int size, int arg1);

void func_ov004_021f7f48(void) {
    if (data_ov004_02293c2c != 0) {
        return;
    }
    data_ov004_02293c2c = (int)func_ov004_021ff97c(0x1e60, 0x20);
}
