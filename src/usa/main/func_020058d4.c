/* func_020058d4: IRQ-bracketed setter for data_02103fcc+0x10. */

#include <nitro/os_irq.h>

extern char data_02103fcc[];

void func_020058d4(int value) {
    volatile unsigned int *reg_ie = (volatile unsigned int *)0x04000210;
    OS_SetIrqMask(*reg_ie & ~1u);
    *(int *)(data_02103fcc + 0x10) = value;
    OS_SetIrqMask(*reg_ie | 1u);
}
