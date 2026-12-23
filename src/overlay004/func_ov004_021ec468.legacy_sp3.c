extern int func_ov004_021fed24(int a);
extern void func_ov004_021e3a88(int a);
extern void func_ov004_021e7958(void (*cb)(void));
extern void func_ov004_021ec414(void);

void func_ov004_021ec468(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    func_ov004_021e3a88(1);
    func_ov004_021e7958(func_ov004_021ec414);
}
