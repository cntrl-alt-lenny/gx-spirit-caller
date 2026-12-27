#include <nitro/os_irq.h>
#include "../game/scene2d.h"

#define REG_IE (*(volatile u32 *)0x04000210)
#define VBLANK_IRQ 1u

void VBlank_SetWirelessCallback(void (*callback)(void)) {
    OS_SetIrqMask(REG_IE & ~VBLANK_IRQ);
    gSharedState.wirelessCallback = callback;
    OS_SetIrqMask(REG_IE | VBLANK_IRQ);
}
