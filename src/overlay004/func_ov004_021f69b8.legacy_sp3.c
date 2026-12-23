extern unsigned char data_ov004_02293c14;
extern void func_ov004_021e3834(int a, int b, int c);
extern void func_ov004_021e3a0c(int a);
extern void func_ov004_021e3ac0(int a);
extern void func_ov004_021e3e68(int index);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f6898(void);
extern void func_ov004_021f68f4(void);

void func_ov004_021f69b8(void)
{
    data_ov004_02293c14 = 0;
    func_ov004_021f68f4();
    func_ov004_021e3e68(8);
    func_ov004_021e3834(0x38, -1, 0);
    func_ov004_021e3ac0(1);
    func_ov004_021e3a0c(0x27);
    func_ov004_021e7958(func_ov004_021f6898);
}
