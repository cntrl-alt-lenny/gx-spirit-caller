#include "../game/object3d.h"
#include <nitro/mi.h>

/* The offsets count from the start of the file. */
typedef struct {
    int active;
    int unk4;
    u16 unk8, unkA;
    int curveOffset;                /* of thirteen FileCurve */
} FileTrack;

typedef struct {
    u16 count, duration;
    int valueOffset;
} FileCurve;

typedef struct ColourTrackFile {
    char pad00[0x18];
    int count, trackOffset;
} ColourTrackFile;

/* The changing colours of a model, one track for each material. Returns 0 when there is no room;
 * what it has allocated by then is not freed. For a track that is not active nothing else is copied
 * from the file. */
ColourTracks *Object3d_CreateColourTracks(ColourTrackFile *file) {
    ColourTracks *out;
    int count;
    int i, j;
    FileTrack *tracks;
    FileCurve *curves;

    out = Memory_AllocForGroup(sizeof(ColourTracks), 4, 0);
    if (out) {
        Fill32(0, out, sizeof(ColourTracks));
        count = file->count;
        out->count = count;
        out->tracks = Memory_AllocForGroup(count * sizeof(ColourTrack *), 4, 0);
        if (!out->tracks) {
            goto failure;
        }
        for (i = 0; i < count; i++) {
            out->tracks[i] = Memory_AllocForGroup(sizeof(ColourTrack), 4, 0);
            if (!out->tracks[i]) {
                goto failure;
            }
            out->tracks[i]->curves = Memory_AllocForGroup(COLOUR_CURVES * sizeof(ColourCurve *), 4, 0);
            if (!out->tracks[i]->curves) {
                goto failure;
            }
            for (j = 0; j < COLOUR_CURVES; j++) {
                out->tracks[i]->curves[j] = Memory_AllocForGroup(sizeof(ColourCurve), 4, 0);
                if (!out->tracks[i]->curves[j]) {
                    goto failure;
                }
            }
        }
        tracks = (FileTrack *)((char *)file + file->trackOffset);
        for (i = 0; i < count; i++) {
            curves = (FileCurve *)((char *)file + tracks[i].curveOffset);
            out->tracks[i]->active = tracks[i].active;
            if (tracks[i].active) {
                out->tracks[i]->unk4 = tracks[i].unk4;
                out->tracks[i]->unk8 = tracks[i].unk8;
                out->tracks[i]->unkA = tracks[i].unkA;
                for (j = 0; j < COLOUR_CURVES; j++) {
                    out->tracks[i]->curves[j]->count = curves[j].count;
                    out->tracks[i]->curves[j]->duration = curves[j].duration;
                    out->tracks[i]->curves[j]->values = (u8 *)file + curves[j].valueOffset;
                }
            }
        }
    }
    return out;
failure:
    return 0;
}
