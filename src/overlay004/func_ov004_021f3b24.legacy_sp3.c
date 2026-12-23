extern int func_ov004_021fed24(int which);
extern void func_ov004_021e85a8(void);
extern void func_ov004_021e3a88(int a);
extern void func_ov004_021e7958(void (*cb)(void));
extern void func_ov004_021f3af0(void);

void func_ov004_021f3b24(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    func_ov004_021e85a8();
    func_ov004_021e3a88(1);
    func_ov004_021e7958(func_ov004_021f3af0);
}
