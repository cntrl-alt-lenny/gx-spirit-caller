extern int func_ov004_021fa838(void);
extern void func_ov004_021f8be8(int value);
extern void func_ov004_021fa84c(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021ec044(void);

void func_ov004_021ec070(void) {
    if (func_ov004_021fa838() != 0) {
        return;
    }
    func_ov004_021f8be8(6);
    func_ov004_021fa84c();
    func_ov004_021e7958(func_ov004_021ec044);
}
