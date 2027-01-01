#include "game/display_load.h"
#include "game/hw_registers.h"
#include <nitro/g3.h>

void G3X_Init(void) {
    G3X_ClearFifo();
    REG_END_VTXS = 0;
    while (REG_GXSTAT & GXSTAT_BUSY) {}
    REG_DISP3DCNT = 0;
    REG_GXSTAT = 0;
    REG_BG0OFS = 0;
    REG_DISP3DCNT |= 0x2000;
    REG_DISP3DCNT |= 0x1000;
    REG_DISP3DCNT &= 0xffffcffd;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 0x10;
    REG_DISP3DCNT &= 0xcffb;
    REG_GXSTAT |= GXSTAT_STACK_ERROR;
    REG_GXSTAT = (REG_GXSTAT & ~0xc0000000) | 0x80000000;
    G3X_InitMtxStack();
    REG_CLEAR_COLOR = 0;
    REG_CLEAR_DEPTH = 0x7fff;
    REG_CLRIMAGE_OFFSET = 0;
    REG_FOG_COLOR = 0;
    REG_FOG_OFFSET = 0;
    REG_BG0CNT &= ~3;
    G3X_InitTable();
    REG_POLYGON_ATTR = 0x1f0080;
    REG_TEXIMAGE_PARAM = 0;
    REG_PLTT_BASE = 0;
}
