#include <nitro/gx.h>

typedef unsigned char u8;
typedef unsigned short u16;
extern u16 gVramBankState[];

void GX_SetBankForClearImage(int v)
{
    u16 c = gVramBankState[0];
    u16 t = gVramBankState[6];
    gVramBankState[0] = ~v & (c | t);
    gVramBankState[6] = v;
    switch (v) {
    case 3:
        *(volatile u8 *)0x04000240 = 0x93;
    case 2:
        *(volatile u8 *)0x04000241 = 0x9b;
        *(volatile u16 *)0x04000060 |= 0x4000;
        break;
    case 12:
        *(volatile u8 *)0x04000242 = 0x93;
    case 8:
        *(volatile u8 *)0x04000243 = 0x9b;
        *(volatile u16 *)0x04000060 |= 0x4000;
        break;
    case 0:
        *(volatile u16 *)0x04000060 &= ~0x4000;
        break;
    case 1:
        *(volatile u8 *)0x04000240 = 0x9b;
        *(volatile u16 *)0x04000060 |= 0x4000;
        break;
    case 4:
        *(volatile u8 *)0x04000242 = 0x9b;
        *(volatile u16 *)0x04000060 |= 0x4000;
        break;
    }
    GX_VRAMCNT_SetLCDC_(gVramBankState[0]);
}
