#include "game/cartridge_slot.h"
#include "game/hw_registers.h"

int CTRDGi_RestoreAccessCycle(CartridgeAccessCycle *self) {
    volatile unsigned short *reg = &REG_EXMEMCNT;
    int v;

    *reg = (self->first << 2) | (*reg & ~0xc);
    v = (self->second << 4) | (*reg & ~0x10);
    *reg = v;
    return v;
}
