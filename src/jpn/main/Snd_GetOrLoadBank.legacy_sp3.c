#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>

#include "../game/library_objects.h"

extern void *NNSi_SndArcLoadFile(int file, SndHeapDisposeCallback dispose, int arg1, int arg2,
    SndHeap *heap);
extern void Snd_DisposeBank(void *memory, int size, int arc, int file);

/* Returns the address of a bank file, loading it into the heap if it is not in memory; with
 * setAddress the archive remembers where it went. */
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
