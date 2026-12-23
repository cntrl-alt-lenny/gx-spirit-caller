extern int data_ov004_02293ba4;

extern int func_ov004_021e36b0(void);
extern void func_ov004_02200aac(int index, int value);
extern void func_ov004_021e3620(void);
extern void func_ov004_021e7958(int value);
extern void func_ov004_021ebfb4(void);

void func_ov004_021ec274(void) {
    if (func_ov004_021e36b0() != 0) {
        return;
    }
    if (data_ov004_02293ba4 == 0) {
        return;
    }
    func_ov004_02200aac(1, data_ov004_02293ba4);
    data_ov004_02293ba4 = 0;
    func_ov004_021e3620();
    func_ov004_021e7958((int)func_ov004_021ebfb4);
}
