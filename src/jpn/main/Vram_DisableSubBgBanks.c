/* Vram_DisableSubBgBanks: thunk — `disableBankForX_(gVramBankState_SubBg)`. */

#include "../game/vram_banks.h"

extern unsigned short gVramBankState_SubBg[];

int Vram_DisableSubBgBanks(void) {
    return disableBankForX_(gVramBankState_SubBg);
}
