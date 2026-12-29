/* Turn off extended background palettes on the sub display before disabling the banks. */

#include "../game/vram_banks.h"

#define DISPCNT (*(volatile unsigned int *)0x04001000)

extern unsigned short gGxVramSubBgExtPlttBank[];

int Vram_DisableSubBgExtPaletteBanks(void) {
    DISPCNT &= ~0x40000000;
    return disableBankForX_(gGxVramSubBgExtPlttBank);
}
