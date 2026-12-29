#include "../game/card_service.h"
#include "../game/rom_header.h"

unsigned int CARDi_ReadRomIDCore(void) {
    CARDi_SetRomOp(0xb8000000, 0);
    *(volatile unsigned int *)0x040001a4 = ((gCardRomHeader->w60 & ~0x07000000) | 0xa7000000) &
        ~0x1fff;
    while (!(*(volatile unsigned int *)0x040001a4 & 0x800000)) {
    }
    return *(volatile unsigned int *)0x04100010;
}
