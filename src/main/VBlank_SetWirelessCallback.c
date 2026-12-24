/* VBlank_SetWirelessCallback: IRQ-bracketed setter for gSharedState+0x8. */

#include <nitro/os_irq.h>

extern char gSharedState[];

void VBlank_SetWirelessCallback(int value) {
    volatile unsigned int *reg_ie = (volatile unsigned int *)0x04000210;
    OS_SetIrqMask(*reg_ie & ~1u);
    *(int *)(gSharedState + 0x8) = value;
    OS_SetIrqMask(*reg_ie | 1u);
}
