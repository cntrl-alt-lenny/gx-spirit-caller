#include "game/display_load.h"
#include "game/hw_registers.h"

int G3X_GetMtxStackLevelPV(int *level) {
    volatile unsigned *reg = &REG_GXSTAT;

    if (*reg & GXSTAT_STACK_BUSY) {
        return -1;
    }
    *level = (*reg & 0x1f00) >> 8;
    return 0;
}
