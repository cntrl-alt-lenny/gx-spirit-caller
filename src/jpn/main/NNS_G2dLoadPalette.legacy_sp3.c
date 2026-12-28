#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

#include "game/sprite_palette.h"

extern void Vram_EndSpritePaletteLoad(void);
extern void Vram_BeginSubSpritePaletteLoad(void);
extern void Vram_EndSubSpritePaletteLoad(void);
extern void NNS_G2dSetImagePaletteLocation(SpritePaletteLocation *palette, int engine, int offset);

/* Load a texture palette or a normal or extended sprite palette, then record its location. */
void NNS_G2dLoadPalette(const SpritePalette *palette, int offset, int engine, SpritePaletteLocation *out) {
    void *data = palette->data;
    int size = palette->unk08;

    DC_FlushRange(data, size);
    switch (engine) {
    case 1:
        if (palette->extended != 0) {
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt(data, offset, size);
            Vram_EndSpritePaletteLoad();
        } else {
            GX_LoadOBJPltt(data, offset, size);
        }
        break;
    case 2:
        if (palette->extended != 0) {
            Vram_BeginSubSpritePaletteLoad();
            GXS_LoadOBJExtPltt(data, offset, size);
            Vram_EndSubSpritePaletteLoad();
        } else {
            GXS_LoadOBJPltt(data, offset, size);
        }
        break;
    case 0:
        GX_BeginLoadTexPltt();
        GX_LoadTexPltt(data, offset, size);
        GX_EndLoadTexPltt();
        break;
    }
    out->format = palette->format;
    out->extended = palette->extended;
    NNS_G2dSetImagePaletteLocation(out, engine, offset);
}
