/* NNS_G2dLoadPalette: run the transfer step selected by mode (0, 1 or 2) over
 * (h->fc, a1, h->f8), then copy h's header to out and call NNS_G2dSetImagePaletteLocation. */
#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

typedef struct {
    int f0;
    int f4;
    int f8;
    void *fc;
} Hdr;

typedef struct {
    int f0;
    int f4;
} Out;

extern void Vram_EndSpritePaletteLoad(void);
extern void Vram_BeginSubSpritePaletteLoad(void);
extern void Vram_EndSubSpritePaletteLoad(void);
extern void NNS_G2dSetImagePaletteLocation(Out *out, int mode, int a);

void NNS_G2dLoadPalette(Hdr *h, int offset, int mode, Out *out) {
    void *p = h->fc;
    int n = h->f8;

    DC_FlushRange(p, n);
    switch (mode) {
    case 1:
        if (h->f4 != 0) {
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt(p, offset, n);
            Vram_EndSpritePaletteLoad();
        } else {
            GX_LoadOBJPltt(p, offset, n);
        }
        break;
    case 2:
        if (h->f4 != 0) {
            Vram_BeginSubSpritePaletteLoad();
            GXS_LoadOBJExtPltt(p, offset, n);
            Vram_EndSubSpritePaletteLoad();
        } else {
            GXS_LoadOBJPltt(p, offset, n);
        }
        break;
    case 0:
        GX_BeginLoadTexPltt();
        GX_LoadTexPltt(p, offset, n);
        GX_EndLoadTexPltt();
        break;
    }
    out->f0 = h->f0;
    out->f4 = h->f4;
    NNS_G2dSetImagePaletteLocation(out, mode, offset);
}
