#include <nitro/gx.h>
#include "../game/vram_banks.h"

void GX_SetBankForOBJ(int banks) {
    gVramBankState[VRAM_USE_LCDC] =
        ~banks & (gVramBankState[VRAM_USE_LCDC] | gVramBankState[VRAM_USE_OBJ]);
    gVramBankState[VRAM_USE_OBJ] = banks;
    switch (banks) {
    case 0:
        break;
    case VRAM_BANK_A | VRAM_BANK_B:
        REG_VRAMCNT_B = 0x8a;
    case VRAM_BANK_A:
        REG_VRAMCNT_A = 0x82;
        break;
    case VRAM_BANK_B:
        REG_VRAMCNT_B = 0x82;
        break;
    case VRAM_BANK_E | VRAM_BANK_F | VRAM_BANK_G:
        REG_VRAMCNT_G = 0x9a;
    case VRAM_BANK_E | VRAM_BANK_F:
        REG_VRAMCNT_F = 0x92;
    case VRAM_BANK_E:
        REG_VRAMCNT_E = 0x82;
        break;
    case VRAM_BANK_E | VRAM_BANK_G:
        REG_VRAMCNT_G = 0x92;
        REG_VRAMCNT_E = 0x82;
        break;
    case VRAM_BANK_F | VRAM_BANK_G:
        REG_VRAMCNT_G = 0x8a;
    case VRAM_BANK_F:
        REG_VRAMCNT_F = 0x82;
        break;
    case VRAM_BANK_G:
        REG_VRAMCNT_G = 0x82;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[VRAM_USE_LCDC]);
}
