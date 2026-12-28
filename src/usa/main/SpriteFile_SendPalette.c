#include "../game/sprite_list.h"
#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

/* Begin and end the sub engine transfer. */
extern void Vram_BeginSubSpritePaletteLoad(void);
extern void Vram_EndSubSpritePaletteLoad(void);
extern void NNS_G2dSetImagePaletteLocation(SpritePaletteLocation *location, int engine, int offset);

void SpriteFile_SendPalette(SpritePalette *palette, int offset, int engine,
    SpritePaletteLocation *location, int size) {
    DC_FlushRange(palette->data, size);
    switch (engine) {
    case VRAM_2D_MAIN:
        if (palette->extended != 0) {
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt(palette->data, offset, size);
            Vram_EndSpritePaletteLoad();
        } else {
            GX_LoadOBJPltt(palette->data, offset, size);
        }
        break;
    case VRAM_2D_SUB:
        if (palette->extended != 0) {
            Vram_BeginSubSpritePaletteLoad();
            GXS_LoadOBJExtPltt(palette->data, offset, size);
            Vram_EndSubSpritePaletteLoad();
        } else {
            GXS_LoadOBJPltt(palette->data, offset, size);
        }
        break;
    case 0:
        GX_BeginLoadTexPltt();
        GX_LoadTexPltt(palette->data, offset, size);
        GX_EndLoadTexPltt();
        break;
    }
    location->format = palette->format;
    location->extended = palette->extended;
    NNS_G2dSetImagePaletteLocation(location, engine, offset);
}
