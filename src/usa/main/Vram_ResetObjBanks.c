/* Vram_ResetObjBanks: thunk — `resetBankForX_(gGxVramObjBank)`. */

#include "../game/vram_reset.h"

extern unsigned short gGxVramObjBank[];

int Vram_ResetObjBanks(void) {
    return resetBankForX_(gGxVramObjBank);
}
