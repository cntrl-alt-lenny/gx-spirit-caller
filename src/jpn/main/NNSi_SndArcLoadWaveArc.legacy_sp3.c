/* NNSi_SndArcLoadWaveArc: NNS_SndArcGetWaveArcInfo returns a Packed0203a5d4* (see
 * Sound_LoadBankWaveArchives.c for the established bitfield type: low24 data +
 * hibyte tag byte, packed into one word). */

#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>

#include "../game/library_objects.h"

typedef struct {
    unsigned int low24 : 24;
    unsigned int hibyte : 8;
} Packed0203a5d4;

extern void *LoadWaveArcTable(unsigned int file, SndHeap *heap, int setAddress);
extern void *Snd_GetOrLoadWaveArchive(int file, SndHeap *heap, int setAddress);

int NNSi_SndArcLoadWaveArc(int waveArchive, unsigned int flags, SndHeap *heap, int setAddress,
    void **out) {
    Packed0203a5d4 *obj = NNS_SndArcGetWaveArcInfo(waveArchive);
    void *result;

    if (obj == 0) {
        return 5;
    }

    if (flags & 4) {
        if (obj->hibyte & 1) {
            result = LoadWaveArcTable(obj->low24, heap, setAddress);
        } else {
            result = Snd_GetOrLoadWaveArchive(obj->low24, heap, setAddress);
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
