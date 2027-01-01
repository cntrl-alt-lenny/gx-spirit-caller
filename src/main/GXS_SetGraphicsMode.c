#include "game/hw_registers.h"

void GXS_SetGraphicsMode(unsigned int v) {
    volatile unsigned int *p = &REG_DB_DISPCNT;
    *p = (*p & ~0x7u) | v;
}
