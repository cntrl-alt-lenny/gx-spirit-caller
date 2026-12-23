extern int func_ov004_021e36b0(void);
extern int func_ov004_021e82f8(void);
extern void func_ov004_021e3638(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021eb494(void);

void func_ov004_021eb4b0(void) {
    if (func_ov004_021e36b0() == -2) {
        return;
    }
    if (func_ov004_021e82f8() == 0) {
        return;
    }
    func_ov004_021e3638();
    func_ov004_021e7958(func_ov004_021eb494);
}
