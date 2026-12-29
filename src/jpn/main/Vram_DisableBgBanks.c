/* Vram_DisableBgBanks: thunk — `disableBankForX_(gVramBankState_Bg)`. */

#include "../game/vram_banks.h"

extern unsigned short gVramBankState_Bg[];

int Vram_DisableBgBanks(void) {
    return disableBankForX_(gVramBankState_Bg);
}
