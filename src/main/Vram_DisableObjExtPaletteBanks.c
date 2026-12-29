/* Vram_DisableObjExtPaletteBanks: C-41 MMIO bit-clear + tail-call. */
#include "game/vram_banks.h"

extern unsigned short gVramBankState_ObjExtPltt[];
int Vram_DisableObjExtPaletteBanks(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x80000000u;
    return disableBankForX_(gVramBankState_ObjExtPltt);
}
