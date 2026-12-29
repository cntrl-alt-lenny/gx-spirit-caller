#include "../game/heap_ops.h"
#include "../game/sequence_player.h"
#include "../game/library_objects.h"

void NNS_SndHeapDestroy(struct SndHeap *p) {
    NNS_SndHeapClear(p);
    NNS_FndDestroyFrmHeap(p->frameHeap);
}
