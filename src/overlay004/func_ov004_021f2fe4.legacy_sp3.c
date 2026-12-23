extern unsigned char data_ov004_02293bd8;
extern void func_ov004_021f2f48(void);
extern void func_ov004_021e3e48(void);
extern void func_ov004_021e3a0c(int id);
extern void func_ov004_021e3030(int mode);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f2f0c(void);

void func_ov004_021f2fe4(void)
{
    data_ov004_02293bd8 = 0;
    func_ov004_021f2f48();
    func_ov004_021e3e48();
    func_ov004_021e3a0c(0x25);
    func_ov004_021e3030(1);
    func_ov004_021e7958(func_ov004_021f2f0c);
}
