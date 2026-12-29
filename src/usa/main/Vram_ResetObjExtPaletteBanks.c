#include "../game/gx_banks.h"
#include "../game/vram_reset.h"

int Vram_ResetObjExtPaletteBanks(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x80000000u;
    return resetBankForX_(gVramBankState_ObjExtPltt);
}
