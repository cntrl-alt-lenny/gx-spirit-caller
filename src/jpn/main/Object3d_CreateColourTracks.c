#include "../game/object3d.h"
#include <nitro/mi.h>

/* The offsets count from the start of the file. */
typedef struct {
    int active;
    int unk4;
    u16 unk8, unkA;
    int curveOffset;                /* of thirteen ColourFileCurve */
} ColourFileTrack;

typedef struct {
    u16 count, duration;
    int valueOffset;
} ColourFileCurve;

typedef struct ColourTrackFile {
    char pad00[0x18];
    int count, trackOffset;
} ColourTrackFile;

/* The changing colours of a model, one track for each material. Returns 0 when there is no room;
 * what it has allocated by then is not freed. For a track that is not active nothing else is copied
 * from the file. */
ColourTracks *Object3d_CreateColourTracks(ColourTrackFile *file) {
    ColourTracks *animation;
    int count;
    int trackIndex, curveIndex;
    ColourFileTrack *tracks;
    ColourFileCurve *curves;

    animation = Memory_AllocForGroup(sizeof(ColourTracks), 4, 0);
    if (animation) {
        Fill32(0, animation, sizeof(ColourTracks));
        count = file->count;
        animation->count = count;
        animation->tracks = Memory_AllocForGroup(count * sizeof(ColourTrack *), 4, 0);
        if (!animation->tracks) {
            goto allocationFailed;
        }
        for (trackIndex = 0; trackIndex < count; trackIndex++) {
            animation->tracks[trackIndex] = Memory_AllocForGroup(sizeof(ColourTrack), 4, 0);
            if (!animation->tracks[trackIndex]) {
                goto allocationFailed;
            }
            animation->tracks[trackIndex]->curves =
                Memory_AllocForGroup(COLOUR_CURVES * sizeof(ColourCurve *), 4, 0);
            if (!animation->tracks[trackIndex]->curves) {
                goto allocationFailed;
            }
            for (curveIndex = 0; curveIndex < COLOUR_CURVES; curveIndex++) {
                animation->tracks[trackIndex]->curves[curveIndex] =
                    Memory_AllocForGroup(sizeof(ColourCurve), 4, 0);
                if (!animation->tracks[trackIndex]->curves[curveIndex]) {
                    goto allocationFailed;
                }
            }
        }
        tracks = (ColourFileTrack *)((char *)file + file->trackOffset);
        for (trackIndex = 0; trackIndex < count; trackIndex++) {
            curves = (ColourFileCurve *)((char *)file + tracks[trackIndex].curveOffset);
            animation->tracks[trackIndex]->active = tracks[trackIndex].active;
            if (tracks[trackIndex].active) {
                animation->tracks[trackIndex]->unk4 = tracks[trackIndex].unk4;
                animation->tracks[trackIndex]->unk8 = tracks[trackIndex].unk8;
                animation->tracks[trackIndex]->unkA = tracks[trackIndex].unkA;
                for (curveIndex = 0; curveIndex < COLOUR_CURVES; curveIndex++) {
                    animation->tracks[trackIndex]->curves[curveIndex]->count =
                        curves[curveIndex].count;
                    animation->tracks[trackIndex]->curves[curveIndex]->duration =
                        curves[curveIndex].duration;
                    animation->tracks[trackIndex]->curves[curveIndex]->values =
                        (u8 *)file + curves[curveIndex].valueOffset;
                }
            }
        }
    }
    return animation;
allocationFailed:
    return 0;
}
