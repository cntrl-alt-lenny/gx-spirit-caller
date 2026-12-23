extern void func_ov004_021f6164(void);
extern void func_ov004_021f6160(void);
extern int func_ov004_021fa838(void);
/* no parameter list: its definition types the argument void *, but a plain number is passed here */
extern int func_ov004_021f8be8();
extern void func_ov004_021fa84c(void);
extern void func_ov004_021e7958(void (*a0)(void));
extern void func_ov004_021f6120(void);

void func_ov004_021f6168(void) {
    func_ov004_021f6164();
    func_ov004_021f6160();
    if (func_ov004_021fa838() != 0) {
        return;
    }
    func_ov004_021f8be8(6);
    func_ov004_021fa84c();
    func_ov004_021f8be8(6);
    func_ov004_021e7958(func_ov004_021f6120);
}
