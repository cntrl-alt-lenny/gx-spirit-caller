#include "../game/cartridge_slot.h"

int CTRDGi_RestoreAccessCycle(CartridgeAccessCycle *self) {
    volatile unsigned short *reg = (volatile unsigned short *)0x04000204;
    int v;

    *reg = (self->first << 2) | (*reg & ~0xc);
    v = (self->second << 4) | (*reg & ~0x10);
    *reg = v;
    return v;
}
