#include "game/memory.h"

#include <nnsys/fnd_heap.h>

extern int func_0207d304(void *block);      /* allocation group */

void Memory_FreeIfGroup(void *block, void *heap, int group) {
    if (group != func_0207d304(block)) {
        return;
    }
    data_02104f1c.blocks--;
    NNS_FndFreeToExpHeap(heap, block);
}
