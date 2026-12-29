#include "../game/object3d.h"
#include <nitro/mi.h>

/* The offsets count from the start of the file. */
typedef struct {
    int active;
    u16 unk4, unk6;
    int curveOffset;                /* of five MatrixFileCurve */
} MatrixFileTrack;

typedef struct {
    int keyCount;
    int unk4;
    int valueOffset, durationOffset;
} MatrixFileCurve;

typedef struct MatrixTrackFile {
    char pad00[0x18];
    int count;
    int trackOffset;
} MatrixTrackFile;

/* The movement of the textures of a model, one track for each material. Returns 0 when there is no
 * room; what it has allocated by then is not freed. */
MatrixTracks *Object3d_CreateMatrixTracks(MatrixTrackFile *file) {
    MatrixTracks *animation = Memory_AllocForGroup(sizeof(MatrixTracks), 4, 0);
    int count;
    int trackIndex, curveIndex;
    MatrixFileCurve *curves;
    MatrixFileTrack *track;

    if (animation) {
        Fill32(0, animation, sizeof(MatrixTracks));
        count = file->count;
        animation->count = count;
        animation->tracks = Memory_AllocForGroup(count * sizeof(MatrixTrack *), 4, 0);
        if (!animation->tracks) {
            goto allocationFailed;
        }
        for (trackIndex = 0; trackIndex < count; trackIndex++) {
            animation->tracks[trackIndex] = Memory_AllocForGroup(sizeof(MatrixTrack), 4, 0);
            if (!animation->tracks[trackIndex]) {
                goto allocationFailed;
            }
            animation->tracks[trackIndex]->curves =
                Memory_AllocForGroup(MATRIX_CURVES * sizeof(MatrixCurve *), 4, 0);
            if (!animation->tracks[trackIndex]->curves) {
                goto allocationFailed;
            }
            for (curveIndex = 0; curveIndex < MATRIX_CURVES; curveIndex++) {
                animation->tracks[trackIndex]->curves[curveIndex] =
                    Memory_AllocForGroup(sizeof(MatrixCurve), 4, 0);
                if (!animation->tracks[trackIndex]->curves[curveIndex]) {
                    goto allocationFailed;
                }
            }
        }
        track = (MatrixFileTrack *)((char *)file + file->trackOffset);
        for (trackIndex = 0; trackIndex < count; trackIndex++, track++) {
            curves = (MatrixFileCurve *)((char *)file + track->curveOffset);
            animation->tracks[trackIndex]->active = track->active;
            animation->tracks[trackIndex]->unk4 = track->unk4;
            animation->tracks[trackIndex]->unk6 = track->unk6;
            for (curveIndex = 0; curveIndex < MATRIX_CURVES; curveIndex++) {
                animation->tracks[trackIndex]->curves[curveIndex]->keyCount =
                    curves[curveIndex].keyCount;
                animation->tracks[trackIndex]->curves[curveIndex]->values =
                    (float *)((char *)file + curves[curveIndex].valueOffset);
                animation->tracks[trackIndex]->curves[curveIndex]->durations =
                    (u16 *)((char *)file + curves[curveIndex].durationOffset);
            }
        }
    }
    return animation;
allocationFailed:
    return 0;
}
