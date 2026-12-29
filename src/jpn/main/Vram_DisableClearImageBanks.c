/* Vram_DisableClearImageBanks: thunk — `disableBankForX_(gVramBankState_ClearImage)`. */

#include "../game/vram_banks.h"

extern unsigned short gVramBankState_ClearImage[];

int Vram_DisableClearImageBanks(void) {
    return disableBankForX_(gVramBankState_ClearImage);
}
