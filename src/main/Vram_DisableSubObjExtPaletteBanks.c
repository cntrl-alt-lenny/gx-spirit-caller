/* Turn off extended sprite palettes on the sub display before disabling the banks. */

#include "game/gx_banks.h"
#include "game/hw_registers.h"
#include "game/vram_banks.h"

int Vram_DisableSubObjExtPaletteBanks(void) {
    REG_DB_DISPCNT &= ~0x80000000;
    return disableBankForX_(gVramBankState_SubObjExtPltt);
}
