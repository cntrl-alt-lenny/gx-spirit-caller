/* Turn off extended background palettes on the sub display before resetting the banks. */

#include "game/gx_banks.h"
#include "game/hw_registers.h"
#include "game/vram_reset.h"

int GX_ResetBankForSubBGExtPltt(void) {
    REG_DB_DISPCNT &= ~0x40000000;
    return resetBankForX_(gGxVramSubBgExtPlttBank);
}
