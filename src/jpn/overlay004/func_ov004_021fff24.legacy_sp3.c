#include "ov004_wifi.h"

typedef void (*IrqHandler)(void *);

extern unsigned int data_ov004_02293a4c;
extern IrqHandler data_ov004_02293a48;

extern unsigned int func_02090574(unsigned int value);
extern IrqHandler func_02090640(unsigned int mask);
extern void func_020906cc(unsigned int mask, IrqHandler callback);
extern unsigned int func_020904c0(unsigned int value);
extern void func_020936a8(void);

#define REG_IE (*(volatile unsigned int *)0x04000210)
#define REG_IME (*(volatile unsigned short *)0x04000208)

void func_ov004_021fff24(void) {
    unsigned short ime;

    data_ov004_02293a4c = REG_IE;
    func_02090574(0x40018);
    func_0209053c(1);
    data_ov004_02293a48 = func_02090640(1);
    func_020906cc(1, (IrqHandler)func_ov004_021ffeac);
    func_020904c0(1);
    ime = REG_IME;
    REG_IME = 1;
    func_020936a8();
}
