#include "game/hw_registers.h"
#include "game/model_resources.h"

void G3d_ResetDrawingState(void)
{
    while (REG_GXSTAT & GXSTAT_BUSY) {
    }
    REG_GXSTAT |= GXSTAT_STACK_ERROR;
    REG_DISP3DCNT |= 0x2000;
    REG_DISP3DCNT |= 0x1000;
    G3d_ResetMatrixStacks();
    REG_POLYGON_ATTR = 0x1f0080;
    REG_TEXIMAGE_PARAM = 0;
    REG_PLTT_BASE = 0;
}
