#include "../game/heap_ops.h"
#include "../game/library_objects.h"

/* Makes [heap, end) an empty frame heap. */
void *InitFrameHeap(FndHeapHead *heap, void *end, unsigned short flags) {
    FndFrmHeapBody *body = (FndFrmHeapBody *)(heap + 1);

    NNSi_FndInitHeapHead(heap, FND_FRMHEAP_SIGNATURE, body + 1, end, flags);
    body->headAlloc = heap->start;
    body->tailAlloc = heap->end;
    body->states = 0;
    return heap;
}
