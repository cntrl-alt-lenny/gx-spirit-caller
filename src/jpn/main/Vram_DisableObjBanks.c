/* Vram_DisableObjBanks: thunk — `disableBankForX_(gGxVramObjBank)`. */

#include "../game/gx_banks.h"
#include "../game/vram_banks.h"

int Vram_DisableObjBanks(void) {
    return disableBankForX_(gGxVramObjBank);
}
