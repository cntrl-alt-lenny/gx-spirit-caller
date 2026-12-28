#include <nitro/gx.h>
#include "../game/vram_banks.h"

void GX_SetBankForSubOBJ(int banks) {
    u16 lcdc = gVramBankState[VRAM_USE_LCDC];
    u16 previous = gVramBankState[VRAM_USE_SUB_OBJ];

    gVramBankState[VRAM_USE_LCDC] = ~banks & (lcdc | previous);
    gVramBankState[VRAM_USE_SUB_OBJ] = banks;
    switch (banks) {
    case 0:
        break;
    case VRAM_BANK_I:
        REG_VRAMCNT_I = 0x82;
        break;
    case VRAM_BANK_D:
        REG_VRAMCNT_D = 0x84;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[VRAM_USE_LCDC]);
}
