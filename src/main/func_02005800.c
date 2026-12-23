/* func_02005800: with the VBlank interrupt off, set the callback kept
 * at data_021040ac+0x4 (0 for none). */

#include <nitro/os_irq.h>

extern char data_021040ac[];

void func_02005800(void (*callback)(void)) {
    volatile unsigned int *reg_ie = (volatile unsigned int *)0x04000210;
    OS_SetIrqMask(*reg_ie & ~1u);
    *(void (**)(void))(data_021040ac + 0x4) = callback;
    OS_SetIrqMask(*reg_ie | 1u);
}
