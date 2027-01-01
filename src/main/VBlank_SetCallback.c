#include <nitro/os_irq.h>
#include "game/hw_registers.h"
#include "game/scene2d.h"

#define VBLANK_IRQ 1u

void VBlank_SetCallback(void (*callback)(void)) {
    OS_SetIrqMask(REG_IE & ~VBLANK_IRQ);
    gSharedState.vblank = callback;
    OS_SetIrqMask(REG_IE | VBLANK_IRQ);
}
