/* Vram_ResetSubObjBanks: thunk — `resetBankForX_(gGxVramSubObjBank)`. */

#include "../game/gx_banks.h"
#include "../game/vram_reset.h"

int Vram_ResetSubObjBanks(void) {
    return resetBankForX_(gGxVramSubObjBank);
}
