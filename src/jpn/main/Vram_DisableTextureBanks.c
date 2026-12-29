/* Vram_DisableTextureBanks: thunk — `disableBankForX_(gVramBankState_Texture)`. */

#include "../game/gx_banks.h"
#include "../game/vram_banks.h"

int Vram_DisableTextureBanks(void) {
    return disableBankForX_(gVramBankState_Texture);
}
