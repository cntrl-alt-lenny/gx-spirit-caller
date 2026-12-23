/* func_020058f0: IRQ-bracketed setter for data_021040ac+0x10. */

#include <nitro/os_irq.h>

extern char data_021040ac[];

void func_020058f0(int value) {
    volatile unsigned int *reg_ie = (volatile unsigned int *)0x04000210;
    OS_SetIrqMask(*reg_ie & ~1u);
    *(int *)(data_021040ac + 0x10) = value;
    OS_SetIrqMask(*reg_ie | 1u);
}
