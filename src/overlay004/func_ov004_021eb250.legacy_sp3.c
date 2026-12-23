extern unsigned char data_ov004_02293b84;
extern void func_ov004_021eb1cc(void);
extern void func_ov004_021e3a0c(int id);
extern void func_ov004_021e7958(int value);
extern void func_ov004_021eb190(void);

void func_ov004_021eb250(void) {
    data_ov004_02293b84 = 0;
    func_ov004_021eb1cc();
    func_ov004_021e3a0c(0x21);
    func_ov004_021e7958((int)func_ov004_021eb190);
}
