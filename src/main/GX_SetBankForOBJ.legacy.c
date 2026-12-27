#include <nitro/gx.h>

typedef unsigned char u8;
typedef unsigned short u16;
extern u16 gVramBankState[];

void GX_SetBankForOBJ(int banks) {
    gVramBankState[0] = ~banks & (gVramBankState[0] | gVramBankState[2]);
    gVramBankState[2] = banks;
    switch (banks) {
    case 0:
        break;
    case 3:
        *(u8 *)0x04000241 = 0x8a;
    case 1:
        *(u8 *)0x04000240 = 0x82;
        break;
    case 2:
        *(u8 *)0x04000241 = 0x82;
        break;
    case 0x70:
        *(u8 *)0x04000246 = 0x9a;
    case 0x30:
        *(u8 *)0x04000245 = 0x92;
    case 0x10:
        *(u8 *)0x04000244 = 0x82;
        break;
    case 0x50:
        *(u8 *)0x04000246 = 0x92;
        *(u8 *)0x04000244 = 0x82;
        break;
    case 0x60:
        *(u8 *)0x04000246 = 0x8a;
    case 0x20:
        *(u8 *)0x04000245 = 0x82;
        break;
    case 0x40:
        *(u8 *)0x04000246 = 0x82;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[0]);
}
