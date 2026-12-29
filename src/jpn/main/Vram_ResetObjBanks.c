/* Vram_ResetObjBanks: thunk — `resetBankForX_(gGxVramObjBank)`. */

#include "../game/gx_banks.h"
#include "../game/vram_reset.h"

int Vram_ResetObjBanks(void) {
    return resetBankForX_(gGxVramObjBank);
}
