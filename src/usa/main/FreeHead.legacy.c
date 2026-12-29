#include "../game/heap_ops.h"
#include "../game/library_objects.h"

/* Frees everything taken from the start of a frame heap. */
void FreeHead(FndHeapHead *heap) {
    FndFrmHeapBody *body = (FndFrmHeapBody *)(heap + 1);

    body->headAlloc = heap->start;
    body->states = 0;
}
