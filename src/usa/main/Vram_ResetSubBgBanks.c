/* Vram_ResetSubBgBanks: thunk — `resetBankForX_(gVramBankState_SubBg)`. */

#include "../game/gx_banks.h"
#include "../game/vram_reset.h"

int Vram_ResetSubBgBanks(void) {
    return resetBankForX_(gVramBankState_SubBg);
}
