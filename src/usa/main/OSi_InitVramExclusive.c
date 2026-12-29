#include "../game/system_start.h"
#include <nitro/types.h>

extern s32 gOsVramLockedBanks;
extern u16 gOsiVramBankOwners[9];

void OSi_InitVramExclusive(void) {
    s32 i;

    gOsVramLockedBanks = 0;
    for (i = 0; i < 9; i++) {
        gOsiVramBankOwners[i] = 0;
    }
}
