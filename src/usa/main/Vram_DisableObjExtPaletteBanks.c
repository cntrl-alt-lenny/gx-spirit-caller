#include "../game/gx_banks.h"
#include "../game/vram_banks.h"

int Vram_DisableObjExtPaletteBanks(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x80000000u;
    return disableBankForX_(gVramBankState_ObjExtPltt);
}
