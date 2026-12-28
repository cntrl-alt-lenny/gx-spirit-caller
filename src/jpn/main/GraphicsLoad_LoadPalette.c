#include "../game/graphics_file.h"

#include <nitro/os_cache.h>

extern void Vram_EndSubSpritePaletteLoad(void);
extern void Vram_BeginSubSpritePaletteLoad(void);
extern void Vram_EndSubBgPaletteLoad(void);
extern void Vram_BeginSubBgPaletteLoad(void);
extern void GX_EndLoadBGExtPltt(void);
extern void GX_LoadBGExtPltt(void *src, int offset, int size);
extern void GX_BeginLoadBGExtPltt(void);

#define EXTENDED_SLOT_SIZE 0x2000       /* 16 palettes of 256 colours */

int GraphicsLoad_LoadPalette(GraphicsLoadRequest *load, PaletteBlock *palette) {
    int size;
    int slot;

    /* The request can give the size in bytes itself. */
    if (load->paletteBytes == 0) {
        size = palette->count * sizeof(palette->colours[0]);
    } else {
        size = load->paletteBytes;
    }
    /* This is load->extendedSlot, but with its sign: 4 to 7 are negative and load nothing. */
    slot = (load->placement << 15) >> 29;

    if (load->paletteOffset < 0 || slot < 0) {
        return 0;
    }
    if (size == 0) {
        return 0;
    }

    DC_FlushRange(palette->colours, size);

    switch (load->layer) {
    case LAYER_OBJ:
        if (load->useExtendedPalette != 0) {
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt(palette->colours, load->paletteOffset + slot * EXTENDED_SLOT_SIZE, size);
            Vram_EndSpritePaletteLoad();
        } else {
            GX_LoadOBJPltt(palette->colours, load->paletteOffset, size);
        }
        break;
    case LAYER_DB_OBJ:
        if (load->useExtendedPalette != 0) {
            Vram_BeginSubSpritePaletteLoad();
            GXS_LoadOBJExtPltt(palette->colours, load->paletteOffset + slot * EXTENDED_SLOT_SIZE, size);
            Vram_EndSubSpritePaletteLoad();
        } else {
            GXS_LoadOBJPltt(palette->colours, load->paletteOffset, size);
        }
        break;
    case LAYER_BG0:
    case LAYER_BG1:
    case LAYER_BG2:
    case LAYER_BG3:
        if (load->useExtendedPalette != 0) {
            GX_BeginLoadBGExtPltt();
            GX_LoadBGExtPltt(palette->colours, load->paletteOffset + slot * EXTENDED_SLOT_SIZE, size);
            GX_EndLoadBGExtPltt();
        } else {
            GX_LoadBGPltt(palette->colours, load->paletteOffset, size);
        }
        break;
    case LAYER_DB_BG0:
    case LAYER_DB_BG1:
    case LAYER_DB_BG2:
    case LAYER_DB_BG3:
        if (load->useExtendedPalette != 0) {
            Vram_BeginSubBgPaletteLoad();
            GXS_LoadBGExtPltt(palette->colours, load->paletteOffset + slot * EXTENDED_SLOT_SIZE, size);
            Vram_EndSubBgPaletteLoad();
        } else {
            GXS_LoadBGPltt(palette->colours, load->paletteOffset, size);
        }
        break;
    default:
        break;
    }

    return 0;
}
