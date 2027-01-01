#include "game/hw_registers.h"
#include "game/vram_banks.h"
#include <nitro/gx.h>

typedef unsigned short u16;

void GX_SetBankForClearImage(int banks) {
    u16 c = gVramBankState[0];
    u16 t = gVramBankState[6];
    gVramBankState[0] = ~banks & (c | t);
    gVramBankState[6] = banks;
    switch (banks) {
    case 3:
        REG_VRAMCNT_A = 0x93;
    case 2:
        REG_VRAMCNT_B = 0x9b;
        REG_DISP3DCNT |= 0x4000;
        break;
    case 12:
        REG_VRAMCNT_C = 0x93;
    case 8:
        REG_VRAMCNT_D = 0x9b;
        REG_DISP3DCNT |= 0x4000;
        break;
    case 0:
        REG_DISP3DCNT &= ~0x4000;
        break;
    case 1:
        REG_VRAMCNT_A = 0x9b;
        REG_DISP3DCNT |= 0x4000;
        break;
    case 4:
        REG_VRAMCNT_C = 0x9b;
        REG_DISP3DCNT |= 0x4000;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[0]);
}
