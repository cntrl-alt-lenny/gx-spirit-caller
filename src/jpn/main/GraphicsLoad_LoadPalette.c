#include "../game/graphics_file.h"

#include <nitro/os_cache.h>

extern void func_0208f0dc(void);
extern void func_0208f19c(void);
extern void func_0208f1c0(void);
extern void func_0208f280(void);
extern void GX_EndLoadBGExtPltt(void);
extern void GX_LoadBGExtPltt(void *src, int offset, int size);
extern void GX_BeginLoadBGExtPltt(void);

int GraphicsLoad_LoadPalette(BackgroundLoad *load, PaletteBlock *palette) {
    int count;
    int slot;

    /* A non-zero override gives the byte count, and slots 4 to 7 are negative. */
    if (load->unk20 == 0) {
        count = palette->count << 1;
    } else {
        count = load->unk20;
    }
    slot = (load->placement << 15) >> 29;

    if (load->paletteOffset < 0 || slot < 0) {
        return 0;
    }
    if (count == 0) {
        return 0;
    }

    DC_FlushRange(palette->colours, count);

    switch (load->layer) {
    case LAYER_OBJ:
        if (load->useExtendedPalette != 0) {
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt(palette->colours, load->paletteOffset + (slot << 13), count);
            func_0208f2a4();
        } else {
            GX_LoadOBJPltt(palette->colours, load->paletteOffset, count);
        }
        break;
    case LAYER_DB_OBJ:
        if (load->useExtendedPalette != 0) {
            func_0208f19c();
            GXS_LoadOBJExtPltt(palette->colours, load->paletteOffset + (slot << 13), count);
            func_0208f0dc();
        } else {
            GXS_LoadOBJPltt(palette->colours, load->paletteOffset, count);
        }
        break;
    case LAYER_BG0:
    case LAYER_BG1:
    case LAYER_BG2:
    case LAYER_BG3:
        if (load->useExtendedPalette != 0) {
            GX_BeginLoadBGExtPltt();
            GX_LoadBGExtPltt(palette->colours, load->paletteOffset + (slot << 13), count);
            GX_EndLoadBGExtPltt();
        } else {
            GX_LoadBGPltt(palette->colours, load->paletteOffset, count);
        }
        break;
    case LAYER_DB_BG0:
    case LAYER_DB_BG1:
    case LAYER_DB_BG2:
    case LAYER_DB_BG3:
        if (load->useExtendedPalette != 0) {
            func_0208f280();
            GXS_LoadBGExtPltt(palette->colours, load->paletteOffset + (slot << 13), count);
            func_0208f1c0();
        } else {
            GXS_LoadBGPltt(palette->colours, load->paletteOffset, count);
        }
        break;
    default:
        break;
    }

    return 0;
}
