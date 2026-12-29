/* Vram_DisableObjBanks: thunk — `disableBankForX_(gGxVramObjBank)`. */

#include "../game/vram_banks.h"

extern unsigned short gGxVramObjBank[];

int Vram_DisableObjBanks(void) {
    return disableBankForX_(gGxVramObjBank);
}
