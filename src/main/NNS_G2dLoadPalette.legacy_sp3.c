/* Transfer the palette to the selected engine and record its location. */
#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

#include "game/sprite_palette.h"

extern void Vram_EndSpritePaletteLoad(void);
extern void Vram_BeginSubSpritePaletteLoad(void);
extern void Vram_EndSubSpritePaletteLoad(void);
extern void NNS_G2dSetImagePaletteLocation(SpritePaletteLocation *out, int mode, int a);

void NNS_G2dLoadPalette(const SpritePalette *h, int offset, int mode, SpritePaletteLocation *out) {
    void *p = h->data;
    int n = h->unk08;

    DC_FlushRange(p, n);
    switch (mode) {
    case 1:
        if (h->extended != 0) {
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt(p, offset, n);
            Vram_EndSpritePaletteLoad();
        } else {
            GX_LoadOBJPltt(p, offset, n);
        }
        break;
    case 2:
        if (h->extended != 0) {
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
    out->format = h->format;
    out->extended = h->extended;
    NNS_G2dSetImagePaletteLocation(out, mode, offset);
}
