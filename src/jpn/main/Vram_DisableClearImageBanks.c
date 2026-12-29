/* Vram_DisableClearImageBanks: thunk — `disableBankForX_(gVramBankState_ClearImage)`. */

#include "../game/gx_banks.h"
#include "../game/vram_banks.h"

int Vram_DisableClearImageBanks(void) {
    return disableBankForX_(gVramBankState_ClearImage);
}
