extern unsigned char data_ov004_02293be4;
extern void func_ov004_021f3bd0(void);
extern void func_ov004_021e3e48(void);
extern int func_ov004_021e3834(int a, int b, int c);
extern void func_ov004_021e3ac0(int a);
extern void func_ov004_021e3a0c(int a);
extern void func_ov004_021e3030(int a);
extern void func_ov004_021f8be8(int a);
extern void func_ov004_021e7958(void (*cb)(void));
extern void func_ov004_021f3b74(void);

void func_ov004_021f3c94(void) {
    data_ov004_02293be4 = 0;
    func_ov004_021f3bd0();
    func_ov004_021e3e48();
    func_ov004_021e3834(0x37, -1, 0);
    func_ov004_021e3ac0(2);
    func_ov004_021e3a0c(0x24);
    func_ov004_021e3030(0);
    func_ov004_021f8be8(0xb);
    func_ov004_021e7958(func_ov004_021f3b74);
}
