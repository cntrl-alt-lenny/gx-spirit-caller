extern unsigned short data_ov004_02293ba0;

extern void func_ov004_021ec510(void);
extern void func_ov004_021e3e48(void);
extern int func_ov004_021e3834(int a, int b, int c);
extern void func_ov004_021e3ac0(int a);
extern void func_ov004_021e3a0c(int a);
extern void func_ov004_021e3030(int a);
extern void func_ov004_021e7774(void);
extern void func_ov004_021f8be8(int a);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021ec4b4(void);

void func_ov004_021ec5d4(void) {
    data_ov004_02293ba0 = 0;
    func_ov004_021ec510();
    func_ov004_021e3e48();
    func_ov004_021e3834(0x36, -1, 0);
    func_ov004_021e3ac0(2);
    func_ov004_021e3a0c(0x22);
    func_ov004_021e3030(0);
    func_ov004_021e7774();
    func_ov004_021f8be8(0xb);
    func_ov004_021e7958(func_ov004_021ec4b4);
}
