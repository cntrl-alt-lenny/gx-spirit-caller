#include "../game/memory.h"

#include <nnsys/fnd_heap.h>

extern int func_0207d21c(void *block);      /* allocation group */

void Memory_FreeIfGroup(void *block, void *heap, int group) {
    if (group != func_0207d21c(block)) {
        return;
    }
    data_02104e3c.blocks--;
    NNS_FndFreeToExpHeap(heap, block);
}
