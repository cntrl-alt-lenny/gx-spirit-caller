#include "../game/script_layers.h"
#include "../game/vram_banks.h"
#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

#include "../game/script_objects.h"

int Script_UploadSpritePalette(ScriptSprite *sprite, void *a, int b, int c) {
    int v;

    if (sprite->isStill) {
        v = sprite->still.data.flags & 1;
    } else {
        v = sprite->animated.data.flags & 1;
    }
    DC_FlushRange(a, c);
    if (sprite->screen == 0) {
        if (v) {
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt(a, b, c);
            Vram_EndSpritePaletteLoad();
        } else {
            GX_LoadOBJPltt(a, b, c);
        }
    } else {
        if (v) {
            Vram_BeginSubSpritePaletteLoad();
            GXS_LoadOBJExtPltt(a, b, c);
            Vram_EndSubSpritePaletteLoad();
        } else {
            GXS_LoadOBJPltt(a, b, c);
        }
    }
    return 1;
}
