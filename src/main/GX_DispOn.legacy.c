#include "game/display_mode.h"
#include "game/display_flag.h"
#include "game/hw_registers.h"

typedef unsigned short u16;
typedef unsigned int u32;

void GX_DispOn(void) {
    u16 mode = gGxDisplayMode;
    u32 m;

    gGX_IsDispOn[0] = 1;
    m = mode;
    if (m != 0) {
        u32 cnt = REG_DISPCNT;
        cnt &= ~0x30000;
        REG_DISPCNT = cnt | (m << 16);
    } else {
        REG_DISPCNT |= 0x10000;
    }
}
