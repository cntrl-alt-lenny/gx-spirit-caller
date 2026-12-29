#include <nitro/mi.h>

#include "../game/object3d.h"

typedef struct TextureTrackFile {
    char pad[0x18];
    int count;
    int trackOffset;
} TextureTrackFile;

typedef struct {
    int active;
    unsigned short keyCount, frameCount;
    int textureOffset, paletteOffset, frameOffset, unk14;
} TextureFileTrack;

TextureTracks *Object3d_CreateTextureTracks(TextureTrackFile *base) {
    TextureTracks *animation;
    int count;
    int trackIndex;
    TextureFileTrack *src;

    animation = Memory_AllocForGroup(sizeof(*animation), 4, 0);
    if (animation) {
        Fill32(0, animation, sizeof(*animation));
        count = base->count;
        animation->count = count;
        animation->tracks = Memory_AllocForGroup(count * sizeof(*animation->tracks), 4, 0);
        if (!animation->tracks) {
            goto allocationFailed;
        }
        for (trackIndex = 0; trackIndex < count; trackIndex++) {
            animation->tracks[trackIndex] = Memory_AllocForGroup(sizeof(TextureTrack), 4, 0);
            if (!animation->tracks[trackIndex]) {
                goto allocationFailed;
            }
            Fill32(0, animation->tracks[trackIndex], sizeof(TextureTrack));
        }
        src = (TextureFileTrack *)((char *)base + base->trackOffset);
        for (trackIndex = 0; trackIndex < count; trackIndex++, src++) {
            animation->tracks[trackIndex]->active = src->active;
            if (src->active) {
                animation->tracks[trackIndex]->keyCount = src->keyCount;
                animation->tracks[trackIndex]->frameCount = src->frameCount;
                animation->tracks[trackIndex]->textures =
                        (void *)(src->textureOffset + (unsigned int)base);
                animation->tracks[trackIndex]->palettes =
                        (void *)(src->paletteOffset + (unsigned int)base);
                animation->tracks[trackIndex]->frames =
                        (void *)(src->frameOffset + (unsigned int)base);
            }
        }
    }
    return animation;
allocationFailed:
    return 0;
}
