#include <nitro/gx.h>

typedef unsigned char u8;
typedef unsigned short u16;

extern u16 gVramBankState[];

void GX_SetBankForSubOBJ(int banks) {
    u16 c = gVramBankState[0];
    u16 t = gVramBankState[10];
    gVramBankState[0] = ~banks & (c | t);
    gVramBankState[10] = banks;
    switch (banks) {
    case 0:
        break;
    case 0x100:
        *(u8 *)0x04000249 = 0x82;
        break;
    case 8:
        *(u8 *)0x04000243 = 0x84;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[0]);
}
