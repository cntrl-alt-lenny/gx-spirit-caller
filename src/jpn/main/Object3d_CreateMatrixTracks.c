#include "../game/object3d.h"
#include <nitro/mi.h>

/* The offsets count from the start of the file. */
typedef struct {
    int active;
    u16 unk4, unk6;
    int curveOffset;                /* of five FileCurve */
} FileTrack;

typedef struct {
    int keyCount;
    int unk4;
    int valueOffset, durationOffset;
} FileCurve;

typedef struct MatrixTrackFile {
    char pad00[0x18];
    int count;
    int trackOffset;
} MatrixTrackFile;

/* The movement of the textures of a model, one track for each material. Returns 0 when there is no
 * room; what it has allocated by then is not freed. */
MatrixTracks *Object3d_CreateMatrixTracks(MatrixTrackFile *file) {
    MatrixTracks *out = Memory_AllocForGroup(sizeof(MatrixTracks), 4, 0);
    int count;
    int i, j;
    FileCurve *curves;
    FileTrack *track;

    if (out) {
        Fill32(0, out, sizeof(MatrixTracks));
        count = file->count;
        out->count = count;
        out->tracks = Memory_AllocForGroup(count * sizeof(MatrixTrack *), 4, 0);
        if (!out->tracks) {
            goto fail;
        }
        for (i = 0; i < count; i++) {
            out->tracks[i] = Memory_AllocForGroup(sizeof(MatrixTrack), 4, 0);
            if (!out->tracks[i]) {
                goto fail;
            }
            out->tracks[i]->curves = Memory_AllocForGroup(MATRIX_CURVES * sizeof(MatrixCurve *), 4, 0);
            if (!out->tracks[i]->curves) {
                goto fail;
            }
            for (j = 0; j < MATRIX_CURVES; j++) {
                out->tracks[i]->curves[j] = Memory_AllocForGroup(sizeof(MatrixCurve), 4, 0);
                if (!out->tracks[i]->curves[j]) {
                    goto fail;
                }
            }
        }
        track = (FileTrack *)((char *)file + file->trackOffset);
        for (i = 0; i < count; i++, track++) {
            curves = (FileCurve *)((char *)file + track->curveOffset);
            out->tracks[i]->active = track->active;
            out->tracks[i]->unk4 = track->unk4;
            out->tracks[i]->unk6 = track->unk6;
            for (j = 0; j < MATRIX_CURVES; j++) {
                out->tracks[i]->curves[j]->keyCount = curves[j].keyCount;
                out->tracks[i]->curves[j]->values =
                    (float *)((char *)file + curves[j].valueOffset);
                out->tracks[i]->curves[j]->durations =
                    (u16 *)((char *)file + curves[j].durationOffset);
            }
        }
    }
    return out;
fail:
    return 0;
}
