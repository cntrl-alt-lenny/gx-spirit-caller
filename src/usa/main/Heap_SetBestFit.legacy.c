/* Replace bit zero and return its previous value. */

#include "../game/heap_ops.h"
#include "../game/library_objects.h"

int Heap_SetBestFit(FndHeapHead *heap, int bestFit) {
    FndExpHeapBody *body = (FndExpHeapBody *)(heap + 1);
    unsigned short mode = body->allocMode;
    unsigned short previous = mode & 1;
    body->allocMode = mode & ~1;
    body->allocMode = body->allocMode | (bestFit & 1);
    return previous;
}
