/* Vram_DisableSubObjBanks: thunk — `disableBankForX_(gGxVramSubObjBank)`. */

#include "../game/gx_banks.h"
#include "../game/vram_banks.h"

int Vram_DisableSubObjBanks(void) {
    return disableBankForX_(gGxVramSubObjBank);
}
