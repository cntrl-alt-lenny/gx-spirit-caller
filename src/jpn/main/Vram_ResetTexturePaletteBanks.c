/* Vram_ResetTexturePaletteBanks: thunk — `resetBankForX_(gVramBankState_TexturePltt)`. */

#include "../game/gx_banks.h"
#include "../game/vram_reset.h"

int Vram_ResetTexturePaletteBanks(void) {
    return resetBankForX_(gVramBankState_TexturePltt);
}
