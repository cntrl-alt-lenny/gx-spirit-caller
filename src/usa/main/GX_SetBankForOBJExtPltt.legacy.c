#include <nitro/gx.h>
#include "../game/vram_banks.h"

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define DISPCNT_OBJ_EXT_PLTT 0x80000000

void GX_SetBankForOBJExtPltt(int banks) {
    u16 lcdc = gVramBankState[VRAM_USE_LCDC];
    u16 previous = gVramBankState[VRAM_USE_OBJ_EXT_PLTT];

    gVramBankState[VRAM_USE_LCDC] = ~banks & (lcdc | previous);
    gVramBankState[VRAM_USE_OBJ_EXT_PLTT] = banks;
    switch (banks) {
    case VRAM_BANK_F:
        REG_DISPCNT |= DISPCNT_OBJ_EXT_PLTT;
        REG_VRAMCNT_F = 0x85;
        break;
    case VRAM_BANK_G:
        REG_DISPCNT |= DISPCNT_OBJ_EXT_PLTT;
        REG_VRAMCNT_G = 0x85;
        break;
    case 0:
        REG_DISPCNT &= ~DISPCNT_OBJ_EXT_PLTT;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[VRAM_USE_LCDC]);
}
