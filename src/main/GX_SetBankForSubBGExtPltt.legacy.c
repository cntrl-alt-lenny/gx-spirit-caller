#include "game/hw_registers.h"
#include "game/vram_banks.h"
#include <nitro/gx.h>

typedef unsigned short u16;

void GX_SetBankForSubBGExtPltt(int banks) {
    u16 c = gVramBankState[0];
    u16 t = gVramBankState[11];
    gVramBankState[0] = ~banks & (c | t);
    gVramBankState[11] = banks;
    switch (banks) {
    case 0x80:
        REG_DB_DISPCNT |= 0x40000000;
        REG_VRAMCNT_H = 0x82;
        break;
    case 0:
        REG_DB_DISPCNT &= ~0x40000000;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[0]);
}
