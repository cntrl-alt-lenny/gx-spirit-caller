/* Vram_ResetBgExtPaletteBanks: C-41 MMIO bit-clear + tail-call. */
#include "game/vram_reset.h"

extern unsigned short gVramBankState_BgExtPltt[];
int Vram_ResetBgExtPaletteBanks(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x40000000u;
    return resetBankForX_(gVramBankState_BgExtPltt);
}
