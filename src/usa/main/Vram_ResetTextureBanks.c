/* Vram_ResetTextureBanks: thunk — `resetBankForX_(gVramBankState_Texture)`. */

#include "../game/vram_reset.h"

extern unsigned short gVramBankState_Texture[];

int Vram_ResetTextureBanks(void) {
    return resetBankForX_(gVramBankState_Texture);
}
