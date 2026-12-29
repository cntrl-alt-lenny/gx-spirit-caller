/* Turn off extended sprite palettes on the sub display before disabling the banks. */

#include "../game/vram_banks.h"

#define DISPCNT (*(volatile unsigned int *)0x04001000)

extern unsigned short gVramBankState_SubObjExtPltt[];

int Vram_DisableSubObjExtPaletteBanks(void) {
    DISPCNT &= ~0x80000000;
    return disableBankForX_(gVramBankState_SubObjExtPltt);
}
