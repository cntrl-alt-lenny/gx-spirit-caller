#include <nitro/mi.h>

#include "../game/object3d.h"

typedef struct VisibilityTrackFile {
    char pad[0x18];
    int count;
    int trackOffset;
} VisibilityTrackFile;

typedef struct {
    int active;
    unsigned short keyCount, frameCount;
    int visibilityOffset, frameOffset;
} VisibilityFileTrack;

VisibilityTracks *Object3d_CreateVisibilityTracks(VisibilityTrackFile *base) {
    VisibilityTracks *animation;
    int count;
    int trackIndex;
    VisibilityFileTrack *src;
    VisibilityFileTrack *cursor;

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
            animation->tracks[trackIndex] = Memory_AllocForGroup(sizeof(VisibilityTrack), 4, 0);
            if (!animation->tracks[trackIndex]) {
                goto allocationFailed;
            }
            Fill32(0, animation->tracks[trackIndex], sizeof(VisibilityTrack));
        }
        src = (VisibilityFileTrack *)((char *)base + base->trackOffset);
        for (trackIndex = 0; trackIndex < count; trackIndex++) {
            cursor = &src[trackIndex];
            animation->tracks[trackIndex]->active = src[trackIndex].active;
            if (src[trackIndex].active) {
                animation->tracks[trackIndex]->keyCount = cursor->keyCount;
                animation->tracks[trackIndex]->frameCount = cursor->frameCount;
                animation->tracks[trackIndex]->visible =
                        (void *)(cursor->visibilityOffset + (unsigned int)base);
                animation->tracks[trackIndex]->frames =
                        (void *)(cursor->frameOffset + (unsigned int)base);
            }
        }
    }
    return animation;
allocationFailed:
    return 0;
}
