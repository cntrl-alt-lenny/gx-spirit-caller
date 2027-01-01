#include "game/card_service.h"
#include "game/hw_registers.h"
#include "game/rom_header.h"

unsigned int CARDi_ReadRomIDCore(void) {
    CARDi_SetRomOp(0xb8000000, 0);
    REG_ROMCTRL = ((gCardRomHeader->w60 & ~0x07000000) | 0xa7000000) & ~0x1fff;
    while (!(REG_ROMCTRL & ROMCTRL_DATA_READY)) {
    }
    return REG_CARD_DATA;
}
