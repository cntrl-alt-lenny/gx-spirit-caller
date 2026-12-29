#include "../game/vram_owners.h"
#include "../game/system_start.h"
#include <nitro/types.h>

void OSi_InitVramExclusive(void) {
    s32 i;

    gOsVramLockedBanks = 0;
    for (i = 0; i < 9; i++) {
        gOsiVramBankOwners[i] = 0;
    }
}
