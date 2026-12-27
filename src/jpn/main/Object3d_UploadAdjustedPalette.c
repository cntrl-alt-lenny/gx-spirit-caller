/* Upload at most one pending palette per call. */
#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

typedef struct {
    void *data;
    int size;
    int offset;
} Palette;

typedef struct {
    char pad[0x1c];
    Palette *palettes;
    char pad2[0x40];
    unsigned int on : 1;
    unsigned int off : 1;
    unsigned int need : 1;
    unsigned int rest : 29;
    char pad3[0x18];
    unsigned int pad7c : 28;
    unsigned int armed : 1;
    unsigned int rest7c : 3;
    char pad4[0x1f8];
    int paletteIndex;
    int parent;
    int f280;
} Object3d;

typedef struct {
    char pad[0xc];
    int count;
    int pad10;
    Object3d *objects;
} ObjectPool;

extern ObjectPool gObject3dState;

int Object3d_UploadAdjustedPalette(void) {
    Object3d *object = gObject3dState.objects;
    int i;
    Palette *palette;

    if (object == 0) {
        return 0;
    }
    for (i = 0; i < gObject3dState.count; i++, object++) {
        if (object->parent == 0 && object->off == 0 && object->on && object->need &&
            object->armed) {
            palette = &object->palettes[object->paletteIndex];
            DC_FlushRange(palette->data, palette->size);
            GX_BeginLoadTexPltt();
            GX_LoadTexPltt(palette->data, palette->offset, palette->size);
            GX_EndLoadTexPltt();
            object->armed = 0;
            return 1;
        }
    }
    return 0;
}
