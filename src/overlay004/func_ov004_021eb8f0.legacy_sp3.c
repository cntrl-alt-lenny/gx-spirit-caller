extern int func_ov004_021fa838(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021eb874(void);

void func_ov004_021eb8f0(void) {
    if (func_ov004_021fa838() == -2) {
        return;
    }
    func_ov004_021e7958(func_ov004_021eb874);
}
