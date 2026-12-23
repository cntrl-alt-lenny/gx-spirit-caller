extern void *data_ov004_02293b14;

extern void func_02092904(void *ptr, int size);
extern void func_0208fbf8(void *ptr, int value, int size);
extern void func_ov004_02200aac(int a, int b);

void func_ov004_021e3de8(int a) {
    func_02092904(data_ov004_02293b14, 0xc0);
    func_0208fbf8(data_ov004_02293b14, 0, 0xc0);
    func_ov004_02200aac(1, a);
}
