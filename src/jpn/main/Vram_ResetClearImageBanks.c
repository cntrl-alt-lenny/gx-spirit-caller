/* Vram_ResetClearImageBanks: thunk — `resetBankForX_(gVramBankState_ClearImage)`. */

#include "../game/vram_reset.h"

extern unsigned short gVramBankState_ClearImage[];

int Vram_ResetClearImageBanks(void) {
    return resetBankForX_(gVramBankState_ClearImage);
}
