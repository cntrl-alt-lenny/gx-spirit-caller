/* Turn off extended sprite palettes on the sub display before disabling the banks. */

#include "../game/gx_banks.h"
#include "../game/vram_banks.h"

#define DISPCNT (*(volatile unsigned int *)0x04001000)

int Vram_DisableSubObjExtPaletteBanks(void) {
    DISPCNT &= ~0x80000000;
    return disableBankForX_(gVramBankState_SubObjExtPltt);
}
