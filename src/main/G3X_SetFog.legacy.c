#include "game/display_load.h"
#include "game/hw_registers.h"

void G3X_SetFog(int a, int b, int c, short d) {
    if (a != 0) {
        REG_FOG_OFFSET = d;
        REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3f40) | ((c << 8) | (b << 6) | 0x80);
    } else {
        REG_DISP3DCNT = REG_DISP3DCNT & 0xcf7f;
    }
}
