extern int func_ov004_021e36b0(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021ebde4(void);

void func_ov004_021ebe00(void) {
    if (func_ov004_021e36b0() == -2) {
        return;
    }
    func_ov004_021e7958(func_ov004_021ebde4);
}
