#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

typedef unsigned int u32;
typedef struct {
    char pad0[0x84];
    u32 flags84;
    char pad88[8];
    u32 flags90;
    char pad94[0xf8];
    short screen;
    char pad18e[0xc];
    unsigned short b0:1, b1:1, b2:1, rest19a:13;
} Obj;

extern void func_0208f0dc(void);
extern void func_0208f19c(void);
extern void func_0208f2a4(void);

int Script_UploadSpritePalette(Obj *o, void *a, int b, int c) {
    int v;

    if (o->b2) {
        v = o->flags84 & 1;
    } else {
        v = o->flags90 & 1;
    }
    DC_FlushRange(a, c);
    if (o->screen == 0) {
        if (v) {
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt(a, b, c);
            func_0208f2a4();
        } else {
            GX_LoadOBJPltt(a, b, c);
        }
    } else {
        if (v) {
            func_0208f19c();
            GXS_LoadOBJExtPltt(a, b, c);
            func_0208f0dc();
        } else {
            GXS_LoadOBJPltt(a, b, c);
        }
    }
    return 1;
}
