#include "../game/library_objects.h"

extern void NNS_SndHeapClear(SndHeap *heap);
extern void NNS_FndDestroyFrmHeap(void *x);

void NNS_SndHeapDestroy(struct SndHeap *p) {
    NNS_SndHeapClear(p);
    NNS_FndDestroyFrmHeap(p->frameHeap);
}
