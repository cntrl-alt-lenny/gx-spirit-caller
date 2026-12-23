extern void func_ov004_021e3620(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021eb350(void);
extern int func_ov004_021feaa8(int arg);

void func_ov004_021eb3c0(void) {
    func_ov004_021e3620();
    func_ov004_021feaa8(8);
    func_ov004_021e7958(func_ov004_021eb350);
}
