#include "../game/system_start.h"
#include <nitro/types.h>
#include <nitro/os_irq.h>

extern u32 Os_CountLeadingZeros(u32);
extern unsigned int gOsVramLockedBanks;
extern unsigned short gOsiVramBankOwners[];

void OSi_UnlockVram(unsigned int mask, unsigned int owner) {
    unsigned int active;
    int saved;

    saved = OS_DisableIrq();
    active = mask & gOsVramLockedBanks & 0x1ff;
    for (;;) {
        int index = 31 - Os_CountLeadingZeros(active);
        unsigned int inverse;

        if (index < 0) {
            break;
        }
        inverse = ~(1U << index);
        active &= inverse;
        if (owner == gOsiVramBankOwners[index]) {
            gOsiVramBankOwners[index] = 0;
            gOsVramLockedBanks &= inverse;
        }
    }
    OS_RestoreIrq(saved);
}
