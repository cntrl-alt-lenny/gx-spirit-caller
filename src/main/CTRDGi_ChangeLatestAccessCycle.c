#include "game/hw_registers.h"

void CTRDGi_ChangeLatestAccessCycle(int *out) {
    volatile unsigned short *reg = &REG_EXMEMCNT;
    out[0] = (*reg & 0xc) >> 2;
    out[1] = (*reg & 0x10) >> 4;
    *reg = (*reg & ~0xc) | 0xc;
    *reg = *reg & ~0x10;
}
