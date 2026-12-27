#include <nitro/gx.h>

typedef unsigned char u8;
typedef unsigned short u16;

extern u16 gVramBankState[];

void GX_SetBankForTexPltt(int banks) {
    u16 c = gVramBankState[0];
    u16 t = gVramBankState[5];
    gVramBankState[0] = ~banks & (c | t);
    gVramBankState[5] = banks;
    switch (banks) {
    case 0:
        break;
    case 0x40:
        *(u8 *)0x04000246 = 0x83;
        break;
    case 0x60:
        *(u8 *)0x04000246 = 0x8b;
    case 0x20:
        *(u8 *)0x04000245 = 0x83;
        break;
    case 0x70:
        *(u8 *)0x04000246 = 0x9b;
    case 0x30:
        *(u8 *)0x04000245 = 0x93;
    case 0x10:
        *(u8 *)0x04000244 = 0x83;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[0]);
}
