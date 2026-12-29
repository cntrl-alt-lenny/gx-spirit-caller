/* Vram_DisableSubBgBanks: thunk — `disableBankForX_(gVramBankState_SubBg)`. */

#include "../game/gx_banks.h"
#include "../game/vram_banks.h"

int Vram_DisableSubBgBanks(void) {
    return disableBankForX_(gVramBankState_SubBg);
}
