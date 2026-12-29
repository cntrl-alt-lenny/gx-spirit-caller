/* Turn off extended background palettes on the sub display before resetting the banks. */

#include "../game/vram_reset.h"

#define DISPCNT (*(volatile unsigned int *)0x04001000)

extern unsigned short gGxVramSubBgExtPlttBank[];

int GX_ResetBankForSubBGExtPltt(void) {
    DISPCNT &= ~0x40000000;
    return resetBankForX_(gGxVramSubBgExtPlttBank);
}
