/* Turn off extended sprite palettes on the sub display before resetting the banks. */

#include "game/gx_banks.h"
#include "game/hw_registers.h"
#include "game/vram_reset.h"

int GX_ResetBankForSubOBJExtPltt(void) {
    REG_DB_DISPCNT &= ~0x80000000;
    return resetBankForX_(gVramBankState_SubObjExtPltt);
}
