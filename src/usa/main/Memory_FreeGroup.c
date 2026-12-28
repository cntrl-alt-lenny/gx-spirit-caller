#include "../game/memory.h"

/* Visit every block of the heap. */
extern void Heap_VisitAllocatedBlocks(void *head, void (*fn)(void *block, void *heap, int group), int group);

void Memory_FreeGroup(int group) {
    Heap_VisitAllocatedBlocks(gMemoryState.heap, Memory_FreeIfGroup, group);
}
