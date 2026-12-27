#include <nitro/gx.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern u16 gVramBankState[];

void GX_SetBankForOBJExtPltt(int banks) {
    u16 c = gVramBankState[0];
    u16 t = gVramBankState[8];
    gVramBankState[0] = ~banks & (c | t);
    gVramBankState[8] = banks;
    switch (banks) {
    case 0x20:
        *(u32 *)0x04000000 |= 0x80000000;
        *(u8 *)0x04000245 = 0x85;
        break;
    case 0x40:
        *(u32 *)0x04000000 |= 0x80000000;
        *(u8 *)0x04000246 = 0x85;
        break;
    case 0:
        *(u32 *)0x04000000 &= ~0x80000000;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[0]);
}
