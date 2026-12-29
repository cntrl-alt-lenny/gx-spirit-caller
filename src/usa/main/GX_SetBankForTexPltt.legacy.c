#include "../game/vram_banks.h"
#include <nitro/gx.h>

typedef unsigned char u8;
typedef unsigned short u16;

/* Entries of gVramBankState: the banks that each use has now. */
#define BANKS_LCDC 0
#define BANKS_TEX_PLTT 5

#define BANK_E 0x10
#define BANK_F 0x20
#define BANK_G 0x40

#define REG_VRAMCNT_E (*(u8 *)0x04000244)
#define REG_VRAMCNT_F (*(u8 *)0x04000245)
#define REG_VRAMCNT_G (*(u8 *)0x04000246)
/* Switched on for texture palettes, place is the bank's offset, 0 to 3. */
#define TEX_PLTT_AT(place) (0x83 | (place) << 3)

/* Old banks that are not in `banks` go back to the processor. */
void GX_SetBankForTexPltt(int banks) {
    u16 lcdcBanks = gVramBankState[BANKS_LCDC];
    u16 oldBanks = gVramBankState[BANKS_TEX_PLTT];

    gVramBankState[BANKS_LCDC] = ~banks & (lcdcBanks | oldBanks);
    gVramBankState[BANKS_TEX_PLTT] = banks;
    switch (banks) {
    case 0:
        break;
    case BANK_G:
        REG_VRAMCNT_G = TEX_PLTT_AT(0);
        break;
    case BANK_F | BANK_G:
        REG_VRAMCNT_G = TEX_PLTT_AT(1);
        /* fall through */
    case BANK_F:
        REG_VRAMCNT_F = TEX_PLTT_AT(0);
        break;
    case BANK_E | BANK_F | BANK_G:
        REG_VRAMCNT_G = TEX_PLTT_AT(3);
        /* fall through */
    case BANK_E | BANK_F:
        REG_VRAMCNT_F = TEX_PLTT_AT(2);
        /* fall through */
    case BANK_E:
        REG_VRAMCNT_E = TEX_PLTT_AT(0);
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[BANKS_LCDC]);
}
