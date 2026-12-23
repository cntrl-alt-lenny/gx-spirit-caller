typedef void (*IrqCallback)(int);

extern unsigned int data_ov004_02293cac;
extern IrqCallback data_ov004_02293ca8;

extern unsigned int func_0209065c(unsigned int value);
extern unsigned int func_02090624(unsigned int mask);
extern IrqCallback func_02090728(unsigned int mask);
extern void func_020907b4(unsigned int mask, IrqCallback callback);
extern unsigned int func_020905a8(unsigned int value);
extern void func_02093790(void);
extern void func_ov004_0220010c(int);

#define REG_IE (*(volatile unsigned int *)0x04000210)
#define REG_IME (*(volatile unsigned short *)0x04000208)

void func_ov004_02200184(void) {
    unsigned short ime;

    data_ov004_02293cac = REG_IE;
    func_0209065c(0x40018);
    func_02090624(1);
    data_ov004_02293ca8 = func_02090728(1);
    func_020907b4(1, func_ov004_0220010c);
    func_020905a8(1);
    ime = REG_IME;
    REG_IME = 1;
    func_02093790();
}
