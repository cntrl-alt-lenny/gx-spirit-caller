/* G2_GetBG1ScrPtr: BG screen base address from DISPCNT and BGxCNT. */

#include "game/hw_registers.h"

void *G2_GetBG1ScrPtr(void) {
    int sz = (REG_BG1CNT & 0x1f00) >> 8;
    int base = (REG_DISPCNT & 0x38000000) >> 27;
    return (void *)(0x06000000 + (base << 16) + (sz << 11));
}
