#include <nitro/gx.h>

typedef unsigned char u8;
typedef unsigned short u16;

extern u16 data_021a6304[];

void GX_SetBankForSubOBJ(int v)
{
    u16 c = data_021a6304[0];
    u16 t = data_021a6304[10];
    data_021a6304[0] = ~v & (c | t);
    data_021a6304[10] = v;
    switch (v) {
    case 0:
        break;
    case 0x100:
        *(u8 *)0x04000249 = 0x82;
        break;
    case 8:
        *(u8 *)0x04000243 = 0x84;
        break;
    }
    GX_VRAMCNT_SetLCDC_(data_021a6304[0]);
}
