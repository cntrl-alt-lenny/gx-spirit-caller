#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

#include "../game/script_objects.h"

extern void GX_BeginLoadBGExtPltt(void);
extern void GX_LoadBGExtPltt(void *src, int offset, int size);
extern void GX_EndLoadBGExtPltt(void);
extern void Vram_BeginSubBgPaletteLoad(void);
extern void Vram_EndSubBgPaletteLoad(void);

int Script_UploadBackgroundPalette(ScriptBackground *background, void *colours, int offset, int size) {
    int extended;

    if (background->hasData) {
        extended = background->data.flags & 1;
        if (extended) {
            offset += ((int)(background->load.placement << 15) >> 29) << 13;
        }
    } else {
        extended = background->data.paletteOffset & 1;
    }
    DC_FlushRange(colours, size);
    switch (background->layer) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (extended) {
            GX_BeginLoadBGExtPltt();
            GX_LoadBGExtPltt(colours, offset, size);
            GX_EndLoadBGExtPltt();
        } else {
            GX_LoadBGPltt(colours, offset, size);
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        if (extended) {
            Vram_BeginSubBgPaletteLoad();
            GXS_LoadBGExtPltt(colours, offset, size);
            Vram_EndSubBgPaletteLoad();
        } else {
            GXS_LoadBGPltt(colours, offset, size);
        }
        break;
    }
    return 1;
}
