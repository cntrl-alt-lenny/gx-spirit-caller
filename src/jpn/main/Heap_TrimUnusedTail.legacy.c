#include "../game/heap_ops.h"
#include "../game/library_objects.h"

/* Shrinks a frame heap to what is taken from its start, and returns its new size in bytes. Returns
 * 0 and changes nothing when blocks are taken from its end. */
int Heap_TrimUnusedTail(FndHeapHead *heap) {
    FndFrmHeapBody *body = (FndFrmHeapBody *)(heap + 1);

    /* A subtraction, not !=, gives the original subs. */
    if (((int)heap->end - (int)body->tailAlloc) != 0) {
        return 0;
    }
    heap->end = body->headAlloc;
    body->tailAlloc = heap->end;
    return (int)heap->end - (int)heap;
}
