/* Vram_ResetClearImageBanks: thunk — `resetBankForX_(gVramBankState_ClearImage)`. */

#include "../game/gx_banks.h"
#include "../game/vram_reset.h"

int Vram_ResetClearImageBanks(void) {
    return resetBankForX_(gVramBankState_ClearImage);
}
