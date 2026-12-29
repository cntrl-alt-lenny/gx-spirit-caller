#include "../game/sound.h"
#include "../game/sound_files.h"
#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>

#include "../game/library_objects.h"

int NNSi_SndArcLoadWaveArc(int waveArchive, unsigned int flags, SndHeap *heap, int setAddress,
    void **out) {
    SoundWaveArcInfo *obj = NNS_SndArcGetWaveArcInfo(waveArchive);
    void *result;

    if (obj == 0) {
        return 5;
    }

    if (flags & 4) {
        if (obj->flags & 1) {
            result = LoadWaveArcTable(obj->fileId, heap, setAddress);
        } else {
            result = Snd_GetOrLoadWaveArchive(obj->fileId, heap, setAddress);
        }
        if (result == 0) {
            return 9;
        }
    } else {
        result = NNS_SndArcGetFileAddress(obj->fileId);
    }

    if (out != 0) {
        *out = result;
    }
    return 0;
}
