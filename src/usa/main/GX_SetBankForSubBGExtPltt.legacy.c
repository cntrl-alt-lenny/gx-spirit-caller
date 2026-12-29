#include "../game/vram_banks.h"
#include <nitro/gx.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

void GX_SetBankForSubBGExtPltt(int banks) {
    u16 c = gVramBankState[0];
    u16 t = gVramBankState[11];
    gVramBankState[0] = ~banks & (c | t);
    gVramBankState[11] = banks;
    switch (banks) {
    case 0x80:
        *(u32 *)0x04001000 |= 0x40000000;
        *(u8 *)0x04000248 = 0x82;
        break;
    case 0:
        *(u32 *)0x04001000 &= ~0x40000000;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[0]);
}
