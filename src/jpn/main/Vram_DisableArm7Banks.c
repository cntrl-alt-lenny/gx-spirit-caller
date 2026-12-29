/* Vram_DisableArm7Banks: thunk — `disableBankForX_(gGxArm7VramBanks)`. */

#include "../game/gx_banks.h"
#include "../game/vram_banks.h"

int Vram_DisableArm7Banks(void) {
    return disableBankForX_(gGxArm7VramBanks);
}
