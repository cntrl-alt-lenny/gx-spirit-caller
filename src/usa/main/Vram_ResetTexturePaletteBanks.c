/* Vram_ResetTexturePaletteBanks: thunk — `resetBankForX_(gVramBankState_TexturePltt)`. */

#include "../game/vram_reset.h"

extern unsigned short gVramBankState_TexturePltt[];

int Vram_ResetTexturePaletteBanks(void) {
    return resetBankForX_(gVramBankState_TexturePltt);
}
