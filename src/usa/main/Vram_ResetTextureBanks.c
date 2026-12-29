/* Vram_ResetTextureBanks: thunk — `resetBankForX_(gVramBankState_Texture)`. */

#include "../game/gx_banks.h"
#include "../game/vram_reset.h"

int Vram_ResetTextureBanks(void) {
    return resetBankForX_(gVramBankState_Texture);
}
