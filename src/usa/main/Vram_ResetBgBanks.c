/* Vram_ResetBgBanks: thunk — `resetBankForX_(gVramBankState_Bg)`. */

#include "../game/vram_reset.h"

extern unsigned short gVramBankState_Bg[];

int Vram_ResetBgBanks(void) {
    return resetBankForX_(gVramBankState_Bg);
}
