extern int func_ov004_021fa81c(void);
extern void func_ov004_021e3638(void);
extern void func_ov004_021f78c8(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021edaec(void);

void func_ov004_021ec8b0(void) {
    if (func_ov004_021fa81c() != 0) {
        return;
    }
    func_ov004_021e3638();
    func_ov004_021f78c8();
    func_ov004_021e7958(func_ov004_021edaec);
}
