/* Vram_ResetBgBanks: thunk — `resetBankForX_(gVramBankState_Bg)`. */

#include "../game/gx_banks.h"
#include "../game/vram_reset.h"

int Vram_ResetBgBanks(void) {
    return resetBankForX_(gVramBankState_Bg);
}
