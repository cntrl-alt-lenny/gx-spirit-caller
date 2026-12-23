extern void func_ov004_021eb5b0(void);
extern void func_ov004_021e3a0c(int);
extern int func_ov004_021e3834(int a, int b, int c);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021eb540(void);
extern unsigned char data_ov004_02293b88;

void func_ov004_021eb64c(void)
{
    func_ov004_021eb5b0();
    func_ov004_021e3a0c(0x20);
    data_ov004_02293b88 = func_ov004_021e3834(0x3c, -1, 0);
    func_ov004_021e7958(func_ov004_021eb540);
}
