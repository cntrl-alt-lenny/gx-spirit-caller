#include <nitro/gx.h>
#include "../game/vram_banks.h"

void GX_SetBankForSubBG(int banks) {
    u16 lcdc = gVramBankState[VRAM_USE_LCDC];
    u16 previous = gVramBankState[VRAM_USE_SUB_BG];

    gVramBankState[VRAM_USE_LCDC] = ~banks & (lcdc | previous);
    gVramBankState[VRAM_USE_SUB_BG] = banks;
    switch (banks) {
    case 0:
        break;
    case VRAM_BANK_C:
        REG_VRAMCNT_C = 0x84;
        break;
    case VRAM_BANK_H | VRAM_BANK_I:
        REG_VRAMCNT_I = 0x81;
    case VRAM_BANK_H:
        REG_VRAMCNT_H = 0x81;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[VRAM_USE_LCDC]);
}
