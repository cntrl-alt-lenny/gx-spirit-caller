/* func_020058d4: IRQ-bracketed setter for gSharedState+0x10. */

#include <nitro/os_irq.h>

extern char gSharedState[];

void func_020058d4(int value) {
    volatile unsigned int *reg_ie = (volatile unsigned int *)0x04000210;
    OS_SetIrqMask(*reg_ie & ~1u);
    *(int *)(gSharedState + 0x10) = value;
    OS_SetIrqMask(*reg_ie | 1u);
}
