/* Switches the extended background palettes off and disables their memory banks. */
#include "game/gx_banks.h"
#include "game/hw_registers.h"
#include "game/vram_banks.h"

int Vram_DisableBgExtPaletteBanks(void) {
    REG_DISPCNT &= ~0x40000000u;
    return disableBankForX_(gVramBankState_BgExtPltt);
}
