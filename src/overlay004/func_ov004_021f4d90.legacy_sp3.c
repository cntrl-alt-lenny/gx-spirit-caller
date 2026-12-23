extern int func_ov004_021e36b0(void);
extern int func_ov004_021f919c(void);
extern void func_ov004_021e3638(void);
extern void func_ov004_021f4d74(void);
extern void func_ov004_021e7958(void (*callback)(void));

void func_ov004_021f4d90(void) {
    if (func_ov004_021e36b0() == -2) {
        return;
    }
    if (func_ov004_021f919c() == 1) {
        return;
    }
    func_ov004_021e3638();
    func_ov004_021e7958(func_ov004_021f4d74);
}
