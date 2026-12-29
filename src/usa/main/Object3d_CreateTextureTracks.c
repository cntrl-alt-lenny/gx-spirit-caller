#include <nitro/mi.h>

#include "../game/object3d.h"

typedef struct TextureTrackFile {
    char pad[0x18];
    int count;
    int offset;
} TextureTrackFile;

typedef struct {
    int kind;
    unsigned short a, b;
    int x, y, z, pad;
} Record;

TextureTracks *Object3d_CreateTextureTracks(TextureTrackFile *base) {
    TextureTracks *out;
    int count;
    int i;
    Record *src;

    out = Memory_AllocForGroup(8, 4, 0);
    if (out) {
        Fill32(0, out, 8);
        count = base->count;
        out->count = count;
        out->tracks = Memory_AllocForGroup((count * 4), 4, 0);
        if (!out->tracks) {
            goto failure;
        }
        for (i = 0; i < count; i++) {
            out->tracks[i] = Memory_AllocForGroup(0x14, 4, 0);
            if (!out->tracks[i]) {
                goto failure;
            }
            Fill32(0, out->tracks[i], 0x14);
        }
        src = (Record *)((char *)base + base->offset);
        for (i = 0; i < count; i++, src++) {
            out->tracks[i]->active = src->kind;
            if (src->kind) {
                out->tracks[i]->keyCount = src->a;
                out->tracks[i]->frameCount = src->b;
                out->tracks[i]->textures = (void *)(src->x + (unsigned int)base);
                out->tracks[i]->palettes = (void *)(src->y + (unsigned int)base);
                out->tracks[i]->frames = (void *)(src->z + (unsigned int)base);
            }
        }
    }
    return out;
failure:
    return 0;
}
