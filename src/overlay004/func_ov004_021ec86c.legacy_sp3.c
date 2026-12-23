extern unsigned char data_ov004_02293ba8;
extern void func_ov004_021ec7e8(void);
extern void func_ov004_021e3e48(void);
extern void func_ov004_021e3a0c(int id);
extern void func_ov004_021f8be8(int value);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021ec7ac(void);

void func_ov004_021ec86c(void) {
    data_ov004_02293ba8 = 0;
    func_ov004_021ec7e8();
    func_ov004_021e3e48();
    func_ov004_021e3a0c(0x23);
    func_ov004_021f8be8(0x10);
    func_ov004_021e7958(func_ov004_021ec7ac);
}
