#include <nitro/gx.h>
#include "../game/vram_banks.h"

#define REG_DISP3DCNT (*(volatile u16 *)0x04000060)
#define DISP3DCNT_TEXTURE 0x0001
/* Two flags that writing 1 clears, so they are written as 0. */
#define DISP3DCNT_ERROR_FLAGS 0x3000

void GX_SetBankForTex(int banks) {
    u16 lcdc = gVramBankState[VRAM_USE_LCDC];
    u16 previous = gVramBankState[VRAM_USE_TEX];

    gVramBankState[VRAM_USE_LCDC] = ~banks & (lcdc | previous);
    gVramBankState[VRAM_USE_TEX] = banks;
    if (banks == 0) {
        REG_DISP3DCNT &= (u16)~(DISP3DCNT_ERROR_FLAGS | DISP3DCNT_TEXTURE);
    } else {
        REG_DISP3DCNT = (REG_DISP3DCNT & ~DISP3DCNT_ERROR_FLAGS) | DISP3DCNT_TEXTURE;
        switch (banks) {
        case VRAM_BANK_A | VRAM_BANK_C:
            REG_VRAMCNT_A = 0x83;
            REG_VRAMCNT_C = 0x8b;
            break;
        case VRAM_BANK_A | VRAM_BANK_D:
            REG_VRAMCNT_A = 0x83;
            REG_VRAMCNT_D = 0x8b;
            break;
        case VRAM_BANK_B | VRAM_BANK_D:
            REG_VRAMCNT_B = 0x83;
            REG_VRAMCNT_D = 0x8b;
            break;
        case VRAM_BANK_A | VRAM_BANK_B | VRAM_BANK_D:
            REG_VRAMCNT_A = 0x83;
            REG_VRAMCNT_B = 0x8b;
            REG_VRAMCNT_D = 0x93;
            break;
        case VRAM_BANK_A | VRAM_BANK_C | VRAM_BANK_D:
            REG_VRAMCNT_A = 0x83;
            REG_VRAMCNT_C = 0x8b;
            REG_VRAMCNT_D = 0x93;
            break;
        case VRAM_BANK_D:
            REG_VRAMCNT_D = 0x83;
            break;
        case VRAM_BANK_C | VRAM_BANK_D:
            REG_VRAMCNT_D = 0x8b;
        case VRAM_BANK_C:
            REG_VRAMCNT_C = 0x83;
            break;
        case VRAM_BANK_B | VRAM_BANK_C | VRAM_BANK_D:
            REG_VRAMCNT_D = 0x93;
        case VRAM_BANK_B | VRAM_BANK_C:
            REG_VRAMCNT_C = 0x8b;
        case VRAM_BANK_B:
            REG_VRAMCNT_B = 0x83;
            break;
        case VRAM_BANK_A | VRAM_BANK_B | VRAM_BANK_C | VRAM_BANK_D:
            REG_VRAMCNT_D = 0x9b;
        case VRAM_BANK_A | VRAM_BANK_B | VRAM_BANK_C:
            REG_VRAMCNT_C = 0x93;
        case VRAM_BANK_A | VRAM_BANK_B:
            REG_VRAMCNT_B = 0x8b;
        case VRAM_BANK_A:
            REG_VRAMCNT_A = 0x83;
            break;
        }
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[VRAM_USE_LCDC]);
}
