/* Vram_DisableSubObjBanks: thunk — `disableBankForX_(gGxVramSubObjBank)`. */

#include "../game/vram_banks.h"

extern unsigned short gGxVramSubObjBank[];

int Vram_DisableSubObjBanks(void) {
    return disableBankForX_(gGxVramSubObjBank);
}
