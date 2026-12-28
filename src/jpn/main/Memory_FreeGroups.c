#include "../game/memory.h"

/* Visit every block of the heap. */
struct FndHeapHead;
extern void Heap_VisitAllocatedBlocks(struct FndHeapHead *head, void (*fn)(void *block, void *heap, int group), int group);

/* Free groups 0 to 2 when changing scenes. The file table is in group 4. */
void Memory_FreeGroups(void) {
    int group;

    for (group = 0; group < 3; group++) {
        Heap_VisitAllocatedBlocks(gMemoryState.heap, Memory_FreeIfGroup, group);
    }
}
