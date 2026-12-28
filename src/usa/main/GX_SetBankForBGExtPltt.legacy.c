#include <nitro/gx.h>
#include "../game/vram_banks.h"

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define DISPCNT_BG_EXT_PLTT 0x40000000

void GX_SetBankForBGExtPltt(int banks) {
    u16 previous = gVramBankState[VRAM_USE_BG_EXT_PLTT];
    u16 lcdc = gVramBankState[VRAM_USE_LCDC];

    gVramBankState[VRAM_USE_LCDC] = ~banks & (lcdc | previous);
    gVramBankState[VRAM_USE_BG_EXT_PLTT] = banks;
    switch (banks) {
    case 0:
        REG_DISPCNT &= ~DISPCNT_BG_EXT_PLTT;
        break;
    case VRAM_BANK_E:
        REG_DISPCNT |= DISPCNT_BG_EXT_PLTT;
        REG_VRAMCNT_E = 0x84;
        break;
    case VRAM_BANK_G:
        REG_DISPCNT |= DISPCNT_BG_EXT_PLTT;
        REG_VRAMCNT_G = 0x8c;
        break;
    case VRAM_BANK_F | VRAM_BANK_G:
        REG_VRAMCNT_G = 0x8c;
    case VRAM_BANK_F:
        REG_VRAMCNT_F = 0x84;
        REG_DISPCNT |= DISPCNT_BG_EXT_PLTT;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[VRAM_USE_LCDC]);
}
