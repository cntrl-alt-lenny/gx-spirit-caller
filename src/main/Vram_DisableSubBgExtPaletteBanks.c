/* Turn off extended background palettes on the sub display before disabling the banks. */

#include "game/gx_banks.h"
#include "game/hw_registers.h"
#include "game/vram_banks.h"

int Vram_DisableSubBgExtPaletteBanks(void) {
    REG_DB_DISPCNT &= ~0x40000000;
    return disableBankForX_(gGxVramSubBgExtPlttBank);
}
