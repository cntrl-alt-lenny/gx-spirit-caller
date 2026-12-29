/* Vram_ResetSubBgBanks: thunk — `resetBankForX_(gVramBankState_SubBg)`. */

#include "../game/vram_reset.h"

extern unsigned short gVramBankState_SubBg[];

int Vram_ResetSubBgBanks(void) {
    return resetBankForX_(gVramBankState_SubBg);
}
