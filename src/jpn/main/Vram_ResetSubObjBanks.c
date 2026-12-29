/* Vram_ResetSubObjBanks: thunk — `resetBankForX_(gGxVramSubObjBank)`. */

#include "../game/vram_reset.h"

extern unsigned short gGxVramSubObjBank[];

int Vram_ResetSubObjBanks(void) {
    return resetBankForX_(gGxVramSubObjBank);
}
