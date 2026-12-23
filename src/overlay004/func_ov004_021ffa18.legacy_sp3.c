extern void func_020945f4(void *dst, int value, unsigned int size);
extern void *func_0207d4dc(unsigned int start, unsigned int len, int arg);
extern void func_02093bfc(void);
extern void *data_ov004_02293c88;

void func_ov004_021ffa18(void *buf) {
    func_020945f4(buf, 0, 0x40000);
    data_ov004_02293c88 = func_0207d4dc((unsigned int)buf, 0x40000, 0);
    if (data_ov004_02293c88 == 0) {
        func_02093bfc();
    }
}
