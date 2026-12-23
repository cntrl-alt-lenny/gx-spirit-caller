#include <nitro/gx.h>

typedef unsigned char u8;
typedef unsigned short u16;

extern u16 data_021a6224[];

void GX_SetBankForTexPltt(int v)
{
    u16 c = data_021a6224[0];
    u16 t = data_021a6224[5];
    data_021a6224[0] = ~v & (c | t);
    data_021a6224[5] = v;
    switch (v) {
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
    GX_VRAMCNT_SetLCDC_(data_021a6224[0]);
}
