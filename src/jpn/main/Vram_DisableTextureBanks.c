/* Vram_DisableTextureBanks: thunk — `disableBankForX_(gVramBankState_Texture)`. */

#include "../game/vram_banks.h"

extern unsigned short gVramBankState_Texture[];

int Vram_DisableTextureBanks(void) {
    return disableBankForX_(gVramBankState_Texture);
}
