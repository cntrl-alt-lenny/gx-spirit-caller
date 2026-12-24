/* VBlank_SetCallback: with the VBlank interrupt off, set the callback kept
 * at gSharedState+0x4 (0 for none). */

#include <nitro/os_irq.h>

extern char gSharedState[];

void VBlank_SetCallback(void (*callback)(void)) {
    volatile unsigned int *reg_ie = (volatile unsigned int *)0x04000210;
    OS_SetIrqMask(*reg_ie & ~1u);
    *(void (**)(void))(gSharedState + 0x4) = callback;
    OS_SetIrqMask(*reg_ie | 1u);
}
