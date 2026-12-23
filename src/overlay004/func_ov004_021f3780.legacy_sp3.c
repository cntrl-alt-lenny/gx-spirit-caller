extern unsigned char data_ov004_02293be0;
extern void func_ov004_021f36e4(void);
extern void func_ov004_021e3e48(void);
extern void func_ov004_021e3a0c(int a);
/* no parameter list: the definition types its argument as a pointer, but the value here is a plain number */
extern int func_ov004_021f8be8();
extern void func_ov004_021e7958(void (*cb)(void));
extern void func_ov004_021f36a8(void);

void func_ov004_021f3780(void) {
    data_ov004_02293be0 = 0;
    func_ov004_021f36e4();
    func_ov004_021e3e48();
    func_ov004_021e3a0c(0x26);
    func_ov004_021f8be8(0x10);
    func_ov004_021e7958(func_ov004_021f36a8);
}
