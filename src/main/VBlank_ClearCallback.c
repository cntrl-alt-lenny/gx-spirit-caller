#include <nitro/os_irq.h>
#include "game/hw_registers.h"
#include "game/scene2d.h"

#define VBLANK_IRQ 1u

void VBlank_ClearCallback(void) {
    OS_SetIrqMask(REG_IE & ~VBLANK_IRQ);
    gSharedState.vblank = 0;
    OS_SetIrqMask(REG_IE | VBLANK_IRQ);
}
