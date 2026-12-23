extern int func_ov004_021fed24(int which);
extern void func_ov004_021e3a88(int value);
extern void func_ov004_021e7958(int value);
extern void func_ov004_021e98ac(void);

void func_ov004_021e98e0(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    func_ov004_021e3a88(2);
    func_ov004_021e7958((int)func_ov004_021e98ac);
}
