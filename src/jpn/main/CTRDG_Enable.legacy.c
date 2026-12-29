#include "../game/cartridge_state.h"
#include "../game/cartridge_slot.h"
#include <nitro/os_irq.h>

extern int CTRDG_IsOptionCartridge(void);
extern void OS_SetDPermissionsForProtectionRegion(unsigned int clearMask, unsigned int setMask);

void CTRDG_Enable(int enabled) {
    int irqState = OS_DisableIrq();
    gCtrdgEnabled = enabled;
    if (!CTRDG_IsOptionCartridge()) {
        OS_SetDPermissionsForProtectionRegion(0xf000, enabled != 0 ? 0x1000 : 0x5000);
    }
    OS_RestoreIrq(irqState);
}
