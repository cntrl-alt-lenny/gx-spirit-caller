/* Vram_DisableArm7Banks: thunk — `disableBankForX_(gGxArm7VramBanks)`. */

#include "../game/vram_banks.h"

extern unsigned short gGxArm7VramBanks[];

int Vram_DisableArm7Banks(void) {
    return disableBankForX_(gGxArm7VramBanks);
}
