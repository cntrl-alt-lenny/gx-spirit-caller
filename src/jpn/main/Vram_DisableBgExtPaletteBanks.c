/* Vram_DisableBgExtPaletteBanks: C-41 MMIO bit-clear + tail-call. */
#include "../game/gx_banks.h"
#include "../game/vram_banks.h"

int Vram_DisableBgExtPaletteBanks(void) {
    *(volatile unsigned int *)0x04000000 &= ~0x40000000u;
    return disableBankForX_(gVramBankState_BgExtPltt);
}
