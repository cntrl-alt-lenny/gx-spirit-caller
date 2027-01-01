#include "game/display_load.h"
#include "game/hw_registers.h"
#include "game/model_resources.h"

void G3d_ResetMatrixStacks(void)
{
    int a;
    int b;
    REG_GXSTAT |= GXSTAT_STACK_ERROR;
    do {
    } while (G3X_GetMtxStackLevelPV(&a) != 0);
    do {
    } while (G3X_GetMtxStackLevelPJ(&b) != 0);
    REG_MTX_MODE = 3;
    REG_MTX_IDENTITY = 0;
    REG_MTX_MODE = 0;
    if (b != 0) {
        REG_MTX_POP = b;
    }
    REG_MTX_MODE = 2;
    REG_MTX_POP = a;
    REG_MTX_IDENTITY = 0;
}
