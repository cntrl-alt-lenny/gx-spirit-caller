/* Vram_DisableBgBanks: thunk — `disableBankForX_(gVramBankState_Bg)`. */

#include "../game/gx_banks.h"
#include "../game/vram_banks.h"

int Vram_DisableBgBanks(void) {
    return disableBankForX_(gVramBankState_Bg);
}
