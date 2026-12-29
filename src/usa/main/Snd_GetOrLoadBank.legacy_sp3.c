#include "../game/sound_files.h"
#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>

#include "../game/library_objects.h"

/* Reuse the loaded bank. On a new load, setAddress tells the archive to keep its address. */
void *Snd_GetOrLoadBank(int file, SndHeap *heap, int setAddress) {
    void *address = NNS_SndArcGetFileAddress(file);
    if (address == 0) {
        void *arc;
        if (setAddress != 0) {
            arc = NNS_SndArcGetCurrent();
        } else {
            arc = 0;
        }
        address = NNSi_SndArcLoadFile(file, Snd_DisposeBank, (int)arc, file, heap);
        if (setAddress != 0 && address != 0) {
            NNS_SndArcSetFileAddress(file, address);
        }
    }
    return address;
}
