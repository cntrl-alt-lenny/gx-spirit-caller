#include "ov004_wifi.h"
#include <nitro/os_irq.h>

typedef void (*IrqHandler)(void *);

extern unsigned int data_ov004_02293a4c;
extern IrqHandler data_ov004_02293a48;

extern IrqHandler OS_GetIrqFunction(unsigned int mask);
extern void OS_EnableInterrupts(void);

#define REG_IE (*(volatile unsigned int *)0x04000210)
#define REG_IME (*(volatile unsigned short *)0x04000208)

void func_ov004_021fff24(void) {
    unsigned short ime;

    data_ov004_02293a4c = REG_IE;
    OS_SetIrqMask(0x40018);
    OS_EnableIrqMask(1);
    data_ov004_02293a48 = OS_GetIrqFunction(1);
    OS_SetIrqFunction(1, (IrqHandler)func_ov004_021ffeac);
    OS_ResetRequestIrqMask(1);
    ime = REG_IME;
    REG_IME = 1;
    OS_EnableInterrupts();
}
