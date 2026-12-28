#include <nitro/gx.h>
#include "../game/vram_banks.h"

void GX_SetBankForBG(int banks) {
    u16 previous = gVramBankState[VRAM_USE_BG];
    u16 lcdc = gVramBankState[VRAM_USE_LCDC];

    gVramBankState[VRAM_USE_LCDC] = ~banks & (lcdc | previous);
    gVramBankState[VRAM_USE_BG] = banks;
    switch (banks) {
    case VRAM_BANK_D:
        REG_VRAMCNT_D = 0x81;
        break;
    case VRAM_BANK_C | VRAM_BANK_D:
        REG_VRAMCNT_D = 0x89;
    case VRAM_BANK_C:
        REG_VRAMCNT_C = 0x81;
        break;
    case VRAM_BANK_B | VRAM_BANK_C | VRAM_BANK_D:
        REG_VRAMCNT_D = 0x91;
    case VRAM_BANK_B | VRAM_BANK_C:
        REG_VRAMCNT_C = 0x89;
    case VRAM_BANK_B:
        REG_VRAMCNT_B = 0x81;
        break;
    case VRAM_BANK_A | VRAM_BANK_B | VRAM_BANK_C | VRAM_BANK_D:
        REG_VRAMCNT_D = 0x99;
    case VRAM_BANK_A | VRAM_BANK_B | VRAM_BANK_C:
        REG_VRAMCNT_C = 0x91;
    case VRAM_BANK_A | VRAM_BANK_B:
        REG_VRAMCNT_B = 0x89;
    case VRAM_BANK_A:
        REG_VRAMCNT_A = 0x81;
        break;
    case VRAM_BANK_A | VRAM_BANK_B | VRAM_BANK_D:
        REG_VRAMCNT_A = 0x81;
        REG_VRAMCNT_B = 0x89;
        REG_VRAMCNT_D = 0x91;
        break;
    case VRAM_BANK_A | VRAM_BANK_C | VRAM_BANK_D:
        REG_VRAMCNT_D = 0x91;
    case VRAM_BANK_A | VRAM_BANK_C:
        REG_VRAMCNT_A = 0x81;
        REG_VRAMCNT_C = 0x89;
        break;
    case VRAM_BANK_A | VRAM_BANK_D:
        REG_VRAMCNT_A = 0x81;
        REG_VRAMCNT_D = 0x89;
        break;
    case VRAM_BANK_B | VRAM_BANK_D:
        REG_VRAMCNT_B = 0x81;
        REG_VRAMCNT_D = 0x89;
        break;
    case VRAM_BANK_E | VRAM_BANK_F | VRAM_BANK_G:
        REG_VRAMCNT_G = 0x99;
    case VRAM_BANK_E | VRAM_BANK_F:
        REG_VRAMCNT_F = 0x91;
    case VRAM_BANK_E:
        REG_VRAMCNT_E = 0x81;
        break;
    case VRAM_BANK_E | VRAM_BANK_G:
        REG_VRAMCNT_G = 0x91;
        REG_VRAMCNT_E = 0x81;
        break;
    case VRAM_BANK_F | VRAM_BANK_G:
        REG_VRAMCNT_G = 0x89;
    case VRAM_BANK_F:
        REG_VRAMCNT_F = 0x81;
        break;
    case VRAM_BANK_G:
        REG_VRAMCNT_G = 0x81;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[VRAM_USE_LCDC]);
}
