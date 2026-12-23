extern void func_ov004_021e3620(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021e8b30(void);
extern int func_ov004_021feaa8(int arg);

void func_ov004_021e8b88(void) {
    func_ov004_021e3620();
    func_ov004_021feaa8(8);
    func_ov004_021e7958(func_ov004_021e8b30);
}
