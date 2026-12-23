extern int func_ov004_021e36b0(void);
extern void func_ov004_021f8be8(int a);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021e9804(void);

void func_ov004_021e982c(void) {
    if (func_ov004_021e36b0() != 0) {
        return;
    }
    func_ov004_021f8be8(7);
    func_ov004_021e7958(func_ov004_021e9804);
}
