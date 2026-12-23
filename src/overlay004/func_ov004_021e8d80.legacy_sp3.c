extern signed char func_ov004_021e36b0(void);
extern void func_ov004_021e3638(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021e8d64(void);

void func_ov004_021e8d80(void) {
    if (func_ov004_021e36b0() == -2) {
        return;
    }
    func_ov004_021e3638();
    func_ov004_021e7958(func_ov004_021e8d64);
}
