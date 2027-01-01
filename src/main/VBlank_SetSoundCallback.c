#include "game/scene.h"
#include <nitro/os_irq.h>
#include "game/hw_registers.h"
#include "game/scene2d.h"

#define VBLANK_IRQ 1u

void VBlank_SetSoundCallback(void (*callback)(void)) {
    OS_SetIrqMask(REG_IE & ~VBLANK_IRQ);
    gSharedState.soundCallback = callback;
    OS_SetIrqMask(REG_IE | VBLANK_IRQ);
}
