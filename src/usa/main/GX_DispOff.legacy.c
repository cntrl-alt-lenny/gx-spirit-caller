#include "../game/display_mode.h"
#include "../game/display_load.h"
#include "../game/display_flag.h"

void GX_DispOff(void) {
    volatile unsigned int *reg = (volatile unsigned int *)0x4000000;
    unsigned int val = *reg;

    gGX_IsDispOn[0] = 0;
    gGxDisplayMode = (short)((val & 0x30000) >> 16);
    *reg = val & ~0x30000;
}
