extern unsigned char data_ov004_02293c10;
extern void func_ov004_021e3a0c(int a);
extern void func_ov004_021e3e68(int index);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f64c8(void);
extern void func_ov004_021f6504(void);
extern void func_ov004_021f8be8(int arg);

void func_ov004_021f65a0(void)
{
    data_ov004_02293c10 = 0;
    func_ov004_021f6504();
    func_ov004_021e3e68(8);
    func_ov004_021e3a0c(0x29);
    func_ov004_021f8be8(0x10);
    func_ov004_021e7958(func_ov004_021f64c8);
}
