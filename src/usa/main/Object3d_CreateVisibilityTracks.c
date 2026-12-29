#include <nitro/mi.h>

#include "../game/object3d.h"

typedef struct VisibilityTrackFile {
    char pad[0x18];
    int count;
    int offset;
} VisibilityTrackFile;

typedef struct {
    int kind;
    unsigned short a, b;
    int x, y;
} Record;

VisibilityTracks *Object3d_CreateVisibilityTracks(VisibilityTrackFile *base) {
    VisibilityTracks *out;
    int count;
    int i;
    Record *src;
    Record *cursor;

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
            out->tracks[i] = Memory_AllocForGroup(0x10, 4, 0);
            if (!out->tracks[i]) {
                goto failure;
            }
            Fill32(0, out->tracks[i], 0x10);
        }
        src = (Record *)((char *)base + base->offset);
        for (i = 0; i < count; i++) {
            cursor = &src[i];
            out->tracks[i]->active = src[i].kind;
            if (src[i].kind) {
                out->tracks[i]->keyCount = cursor->a;
                out->tracks[i]->frameCount = cursor->b;
                out->tracks[i]->visible = (void *)(cursor->x + (unsigned int)base);
                out->tracks[i]->frames = (void *)(cursor->y + (unsigned int)base);
            }
        }
    }
    return out;
failure:
    return 0;
}
