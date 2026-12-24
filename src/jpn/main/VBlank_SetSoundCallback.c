/* VBlank_SetSoundCallback: IRQ-bracketed setter for gSharedState+0xc. */

#include <nitro/os_irq.h>

extern char gSharedState[];

void VBlank_SetSoundCallback(int value) {
    volatile unsigned int *reg_ie = (volatile unsigned int *)0x04000210;
    OS_SetIrqMask(*reg_ie & ~1u);
    *(int *)(gSharedState + 0xc) = value;
    OS_SetIrqMask(*reg_ie | 1u);
}
