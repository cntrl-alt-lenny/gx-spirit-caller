extern void *data_ov004_02293c38;
extern void func_02092904(void *p, int n);
extern void func_0208fb90(void *dst, int value, int size);
extern void func_ov004_021fdd38(void *p);
extern void func_ov004_02200aac(int idx, int value);

void func_ov004_021f8cd4(int value) {
    func_02092904(data_ov004_02293c38, 0x600);
    func_0208fb90(data_ov004_02293c38, 0, 0x600);
    func_ov004_021fdd38(data_ov004_02293c38);
    func_ov004_02200aac(1, value);
}
