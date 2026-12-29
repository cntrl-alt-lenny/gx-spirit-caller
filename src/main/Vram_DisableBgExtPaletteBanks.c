/* Vram_DisableBgExtPaletteBanks: C-41 MMIO bit-clear + tail-call. */
#include "game/vram_banks.h"

extern unsigned short gVramBankState_BgExtPltt[];
int Vram_DisableBgExtPaletteBanks(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x40000000u;
    return disableBankForX_(gVramBankState_BgExtPltt);
}
