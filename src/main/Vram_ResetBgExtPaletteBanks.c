/* Switches the extended background palettes off and resets their memory banks. */
#include "game/gx_banks.h"
#include "game/hw_registers.h"
#include "game/vram_reset.h"

int Vram_ResetBgExtPaletteBanks(void) {
    REG_DISPCNT &= ~0x40000000u;
    return resetBankForX_(gVramBankState_BgExtPltt);
}
