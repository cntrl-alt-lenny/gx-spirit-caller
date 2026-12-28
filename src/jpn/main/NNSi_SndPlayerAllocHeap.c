#include <nnsys/fnd.h>

#include "../game/library_objects.h"

extern SndPlayerGroup gNNSi_SndPlayers[];
extern void NNS_SndHeapClear(SndHeap *heap);

SndHeap *NNSi_SndPlayerAllocHeap(int idx, SndSeqPlayer *o) {
    SndPlayerGroup *e = &gNNSi_SndPlayers[idx];
    SndPlayerHeap *n = NNS_FndGetNextListObject(&e->heapList, 0);

    if (n == 0) {
        return 0;
    }
    NNS_FndRemoveListObject(&e->heapList, n);
    n->player = o;
    o->heap = n;
    NNS_SndHeapClear(n->heap);
    return n->heap;
}
