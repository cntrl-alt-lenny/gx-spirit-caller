/* Gives the level of the projection matrix stack, and returns 0; or -1 while the geometry engine is
 * still busy with the stacks. */
#include "game/display_load.h"
#include "game/hw_registers.h"

int G3X_GetMtxStackLevelPJ(int *level) {
    volatile unsigned *reg = &REG_GXSTAT;

    if (*reg & GXSTAT_STACK_BUSY) {
        return -1;
    }
    *level = (*reg & 0x2000) >> 13;
    return 0;
}
