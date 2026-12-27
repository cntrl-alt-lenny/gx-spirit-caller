#include <nitro/gx.h>

typedef unsigned char u8;
typedef unsigned short u16;

extern u16 gVramBankState[];

void GX_SetBankForSubBG(int banks) {
    u16 c = gVramBankState[0];
    u16 t = gVramBankState[9];
    gVramBankState[0] = ~banks & (c | t);
    gVramBankState[9] = banks;
    switch (banks) {
    case 0:
        break;
    case 4:
        *(u8 *)0x04000242 = 0x84;
        break;
    case 0x180:
        *(u8 *)0x04000249 = 0x81;
    case 0x80:
        *(u8 *)0x04000248 = 0x81;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[0]);
}
