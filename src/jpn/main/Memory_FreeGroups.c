#include "../game/heap_ops.h"
#include "../game/memory.h"

/* Free groups 0 to 2 when changing scenes. The file table is in group 4. */
void Memory_FreeGroups(void) {
    int group;

    for (group = 0; group < 3; group++) {
        Heap_VisitAllocatedBlocks(gMemoryState.heap, Memory_FreeIfGroup, group);
    }
}
