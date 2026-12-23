extern void func_ov004_021e9b6c(void);
extern void func_ov004_021e3e68(int which);
extern int func_ov004_021e3834(int a, int b, int c);
extern void func_ov004_021e9988(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021e992c(void);

void func_ov004_021e9c08(void)
{
    func_ov004_021e9b6c();
    func_ov004_021e3e68(0x11);
    func_ov004_021e3834(0x3a, -1, 0);
    func_ov004_021e9988();
    func_ov004_021e7958(func_ov004_021e992c);
}
