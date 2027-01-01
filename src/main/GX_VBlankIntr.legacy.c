#include "game/hw_registers.h"

int GX_VBlankIntr(int enable) {
    volatile unsigned short *reg = &REG_DISPSTAT;
    int old = *reg & 8;
    if (enable) {
        *reg = *reg | 8;
    } else {
        *reg = *reg & ~8;
    }
    return old;
}
