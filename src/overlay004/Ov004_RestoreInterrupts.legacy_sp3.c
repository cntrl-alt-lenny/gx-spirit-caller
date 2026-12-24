#include "ov004_wifi.h"
#include <nitro/os_irq.h>

/* Switches interrupts off and returns what the switch was. */
static inline BOOL DisableInterrupts(void) {
    u16 enabled = REG_IME;

    REG_IME = 0;
    return enabled;
}

/* Puts the game's interrupts back. */
void Ov004_RestoreInterrupts(void) {
    DisableInterrupts();
    OS_SetIrqMask(gOv004_OldIrqMask);
    OS_SetIrqFunction(IRQ_VBLANK, gOv004_OldVBlankHandler);
}
