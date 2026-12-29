#include "../game/heap_ops.h"
#include "../game/memory.h"

/* Heap_GetBlockGroup  allocation group */

#include <nnsys/fnd_heap.h>

void Memory_FreeIfGroup(void *block, void *heap, int group) {
    if (group != Heap_GetBlockGroup(block)) {
        return;
    }
    gMemoryState.blocks--;
    NNS_FndFreeToExpHeap(heap, block);
}
