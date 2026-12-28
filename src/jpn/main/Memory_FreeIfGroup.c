#include "../game/memory.h"

#include <nnsys/fnd_heap.h>

extern unsigned int Heap_GetBlockGroup(unsigned short *p);      /* allocation group */

void Memory_FreeIfGroup(void *block, void *heap, int group) {
    if (group != Heap_GetBlockGroup(block)) {
        return;
    }
    gMemoryState.blocks--;
    NNS_FndFreeToExpHeap(heap, block);
}
