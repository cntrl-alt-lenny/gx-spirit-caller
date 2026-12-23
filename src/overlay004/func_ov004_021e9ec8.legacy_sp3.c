extern void func_ov004_021e3620(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021e9e58(void);
extern int func_ov004_021feaa8(int arg);

void func_ov004_021e9ec8(void) {
    func_ov004_021e3620();
    func_ov004_021feaa8(8);
    func_ov004_021e7958(func_ov004_021e9e58);
}
