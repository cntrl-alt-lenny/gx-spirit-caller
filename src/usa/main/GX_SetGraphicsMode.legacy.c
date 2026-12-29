#include "../game/display_mode.h"
#include "../game/display_flag.h"

typedef unsigned short u16;
typedef unsigned int u32;

void GX_SetGraphicsMode(u32 displayMode, u32 bgMode, u32 bg0Is3d) {
    u16 flag = gGX_IsDispOn[0];
    u32 v = *(u32 *)0x04000000;
    gGxDisplayMode = displayMode;
    if (flag == 0) {
        displayMode = 0;
    }
    *(u32 *)0x04000000 = (v & 0xfff0fff0) | (displayMode << 16) | bgMode | (bg0Is3d << 3);
    if (gGxDisplayMode == 0) {
        gGX_IsDispOn[0] = 0;
    }
}
