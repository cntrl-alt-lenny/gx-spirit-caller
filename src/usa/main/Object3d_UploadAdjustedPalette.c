/* Upload at most one pending palette per call. */
#include "../game/object_model.h"
#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

#include "../game/object3d.h"

int Object3d_UploadAdjustedPalette(void) {
    Object3d *object = gObject3dState.objects;
    int i;
    ModelPalette *palette;

    if (object == 0) {
        return 0;
    }
    for (i = 0; i < gObject3dState.count; i++, object++) {
        if (object->parent == 0 && object->uploading == 0 && object->used && object->ready &&
            object->paletteAdjusted) {
            palette = &object->model.palettes[object->adjustedPalette];
            DC_FlushRange(palette->colours, palette->size);
            GX_BeginLoadTexPltt();
            GX_LoadTexPltt(palette->colours, palette->address, palette->size);
            GX_EndLoadTexPltt();
            object->paletteAdjusted = 0;
            return 1;
        }
    }
    return 0;
}
