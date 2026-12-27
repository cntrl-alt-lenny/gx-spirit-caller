#include <nitro/gx.h>

typedef unsigned char u8;
typedef unsigned short u16;
extern u16 gVramBankState[];

void GX_SetBankForARM7(int banks) {
    u16 c = gVramBankState[0];
    u16 t = gVramBankState[3];
    gVramBankState[0] = ~banks & (c | t);
    gVramBankState[3] = banks;
    switch (banks) {
    case 12:
        *(u8 *)0x04000243 = 0x8a;
        *(u8 *)0x04000242 = 0x82;
        break;
    case 4:
        *(u8 *)0x04000242 = 0x82;
        break;
    case 8:
        *(u8 *)0x04000243 = 0x82;
        break;
    case 0:
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[0]);
}
