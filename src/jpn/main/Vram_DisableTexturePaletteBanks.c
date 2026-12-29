/* Vram_DisableTexturePaletteBanks: thunk — `disableBankForX_(gVramBankState_TexturePltt)`. */

#include "../game/vram_banks.h"

extern unsigned short gVramBankState_TexturePltt[];

int Vram_DisableTexturePaletteBanks(void) {
    return disableBankForX_(gVramBankState_TexturePltt);
}
