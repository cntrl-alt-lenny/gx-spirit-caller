/* NNSi_SndArcLoadWaveArc: NNS_SndArcGetWaveArcInfo returns a Packed0203a5d4* (see
 * func_0203a584.c for the established bitfield type: low24 data +
 * hibyte tag byte, packed into one word). */

#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>

typedef struct {
    unsigned int low24 : 24;
    unsigned int hibyte : 8;
} Packed0203a5d4;

extern int LoadWaveArcTable(int idx, int pool, int flag);
extern int func_02089d10(int obj0, int obj1, int flag);

int NNSi_SndArcLoadWaveArc(int waveArchive, unsigned int flags, int a2, int a3, int *out) {
    Packed0203a5d4 *obj = NNS_SndArcGetWaveArcInfo(waveArchive);
    int result;

    if (obj == 0) {
        return 5;
    }

    if (flags & 4) {
        if (obj->hibyte & 1) {
            result = LoadWaveArcTable(obj->low24, a2, a3);
        } else {
            result = func_02089d10(obj->low24, a2, a3);
        }
        if (result == 0) {
            return 9;
        }
    } else {
        result = NNS_SndArcGetFileAddress(obj->low24);
    }

    if (out != 0) {
        *out = result;
    }
    return 0;
}
