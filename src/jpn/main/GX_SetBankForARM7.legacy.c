#include <nitro/gx.h>
#include "../game/vram_banks.h"

void GX_SetBankForARM7(int banks) {
    u16 lcdc = gVramBankState[VRAM_USE_LCDC];
    u16 previous = gVramBankState[VRAM_USE_ARM7];

    gVramBankState[VRAM_USE_LCDC] = ~banks & (lcdc | previous);
    gVramBankState[VRAM_USE_ARM7] = banks;
    switch (banks) {
    case VRAM_BANK_C | VRAM_BANK_D:
        REG_VRAMCNT_D = 0x8a;
        REG_VRAMCNT_C = 0x82;
        break;
    case VRAM_BANK_C:
        REG_VRAMCNT_C = 0x82;
        break;
    case VRAM_BANK_D:
        REG_VRAMCNT_D = 0x82;
        break;
    case 0:
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[VRAM_USE_LCDC]);
}
