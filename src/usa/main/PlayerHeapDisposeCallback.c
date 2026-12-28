#include <nnsys/fnd.h>

#include "../game/library_objects.h"

extern SndPlayerGroup gNNSi_SndPlayers[];
struct SndHeap;
extern void NNS_SndHeapDestroy(struct SndHeap *p);

void PlayerHeapDisposeCallback(SndPlayerHeap *o) {
    SndSeqPlayer *l;

    if (o->heap == 0) {
        return;
    }
    NNS_SndHeapDestroy(o->heap);
    l = o->player;
    if (l != 0) {
        l->heap = 0;
        return;
    }
    NNS_FndRemoveListObject(&gNNSi_SndPlayers[o->groupNo].heapList, o);
}
