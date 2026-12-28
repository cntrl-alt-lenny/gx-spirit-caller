#include "../game/library_objects.h"

extern void NNSi_FndInitHeapHead(FndHeapHead *heap,int tag, void *start, void *end,
    unsigned short flags);

/* Makes [heap, end) an empty frame heap. */
void *InitFrameHeap(FndHeapHead *heap, void *end, unsigned short flags) {
    FndFrmHeapBody *body = (FndFrmHeapBody *)(heap + 1);

    NNSi_FndInitHeapHead(heap, FND_FRMHEAP_SIGNATURE, body + 1, end, flags);
    body->headAlloc = heap->start;
    body->tailAlloc = heap->end;
    body->states = 0;
    return heap;
}
