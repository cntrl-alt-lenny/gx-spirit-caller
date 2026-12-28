#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>

#include "../game/library_objects.h"

extern void *NNSi_SndArcLoadFile(int file, SndHeapDisposeCallback dispose, int arg1, int arg2,
    SndHeap *heap);
extern void Snd_DisposeWaveArchive(void *memory, int size, int arc, int file);

/* Like Snd_GetOrLoadBank, for a wave archive file. */
void *Snd_GetOrLoadWaveArchive(int file, SndHeap *heap, int setAddress) {
    void *address;
    void *arc;

    address = NNS_SndArcGetFileAddress(file);
    if (address != 0) {
        goto done;
    }

    if (setAddress == 0) {
        arc = 0;
    } else {
        arc = NNS_SndArcGetCurrent();
    }

    address = NNSi_SndArcLoadFile(file, Snd_DisposeWaveArchive, (int)arc, file, heap);

    if (setAddress != 0 && address != 0) {
        NNS_SndArcSetFileAddress(file, address);
    }

done:
    return address;
}
