/* Vram_DisableTexturePaletteBanks: thunk — `disableBankForX_(gVramBankState_TexturePltt)`. */

#include "../game/gx_banks.h"
#include "../game/vram_banks.h"

int Vram_DisableTexturePaletteBanks(void) {
    return disableBankForX_(gVramBankState_TexturePltt);
}
