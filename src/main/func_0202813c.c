#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

typedef struct {
    char pad0[0x74];
    unsigned int w74;
    char pad78[0x84 - 0x78];
    unsigned int w84;
    char pad88[0xa4 - 0x88];
    int wa4;
    char pada8[0xd4 - 0xa8];
    short hd4;
    char padd6[0xde - 0xd6];
    unsigned short b0 : 1;
    unsigned short b1 : 1;
    unsigned short b2 : 1;
} Obj;

extern void GX_BeginLoadBGExtPltt(void);
extern void GX_LoadBGExtPltt(int a, int b, int c);
extern void GX_EndLoadBGExtPltt(void);
extern void func_0208f368(void);
extern void func_0208f2a8(void);

int func_0202813c(Obj *o, int a, int b, int c) {
    int r4;
    if (o->b2) {
        r4 = o->w84 & 1;
        if (r4) {
            b += ((int)(o->wa4 << 15) >> 29) << 13;
        }
    } else {
        r4 = o->w74 & 1;
    }
    DC_FlushRange(a, c);
    switch (o->hd4) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (r4) {
            GX_BeginLoadBGExtPltt();
            GX_LoadBGExtPltt(a, b, c);
            GX_EndLoadBGExtPltt();
        } else {
            GX_LoadBGPltt(a, b, c);
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        if (r4) {
            func_0208f368();
            GXS_LoadBGExtPltt(a, b, c);
            func_0208f2a8();
        } else {
            GXS_LoadBGPltt(a, b, c);
        }
        break;
    }
    return 1;
}
