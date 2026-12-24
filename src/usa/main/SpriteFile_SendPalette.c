#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

struct S1ee1c {
    int f_0;
    int f_4;
    char _pad[4];
    int f_c;
};

struct OutS1ee1c {
    int f_0;
    int f_4;
};

extern void func_0208f2a4(void);
extern void func_0208f19c(void);
extern void func_0208f0dc(void);
extern void NNS_G2dSetImagePaletteLocation(struct OutS1ee1c *d, int c, int b);

void SpriteFile_SendPalette(struct S1ee1c *a, int b, int c, struct OutS1ee1c *d, int e) {
    DC_FlushRange(a->f_c, e);
    switch (c) {
    case 1:
        if (a->f_4 != 0) {
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt(a->f_c, b, e);
            func_0208f2a4();
        } else {
            GX_LoadOBJPltt(a->f_c, b, e);
        }
        break;
    case 2:
        if (a->f_4 != 0) {
            func_0208f19c();
            GXS_LoadOBJExtPltt(a->f_c, b, e);
            func_0208f0dc();
        } else {
            GXS_LoadOBJPltt(a->f_c, b, e);
        }
        break;
    case 0:
        GX_BeginLoadTexPltt();
        GX_LoadTexPltt(a->f_c, b, e);
        GX_EndLoadTexPltt();
        break;
    }
    d->f_0 = a->f_0;
    d->f_4 = a->f_4;
    NNS_G2dSetImagePaletteLocation(d, c, b);
}
