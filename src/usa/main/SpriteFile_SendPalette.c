#include "../game/sprite_list.h"
#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

/* Begin and end the sub engine transfer. */
extern void func_0208f19c(void);
extern void func_0208f0dc(void);
extern void NNS_G2dSetImagePaletteLocation(SpritePaletteLocation *location, int engine, int offset);

void SpriteFile_SendPalette(SpritePalette *palette, int offset, int engine,
    SpritePaletteLocation *location, int size) {
    DC_FlushRange(palette->data, size);
    switch (engine) {
    case VRAM_2D_MAIN:
        if (palette->extended != 0) {
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt(palette->data, offset, size);
            func_0208f2a4();
        } else {
            GX_LoadOBJPltt(palette->data, offset, size);
        }
        break;
    case VRAM_2D_SUB:
        if (palette->extended != 0) {
            func_0208f19c();
            GXS_LoadOBJExtPltt(palette->data, offset, size);
            func_0208f0dc();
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
