#include "../game/rom_header.h"

extern void CARDi_SetRomOp(unsigned int cmd, unsigned int a);

unsigned int CARDi_ReadRomIDCore(void) {
    CARDi_SetRomOp(0xb8000000, 0);
    *(volatile unsigned int *)0x040001a4 = ((gCardRomHeader->w60 & ~0x07000000) | 0xa7000000) &
        ~0x1fff;
    while (!(*(volatile unsigned int *)0x040001a4 & 0x800000)) {
    }
    return *(volatile unsigned int *)0x04100010;
}
