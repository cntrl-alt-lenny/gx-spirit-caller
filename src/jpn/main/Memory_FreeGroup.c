#include "../game/heap_ops.h"
#include "../game/memory.h"

void Memory_FreeGroup(int group) {
    Heap_VisitAllocatedBlocks(gMemoryState.heap, Memory_FreeIfGroup, group);
}
