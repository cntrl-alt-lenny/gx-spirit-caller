#include "../game/exp_heap_allocator.h"
#include <nnsys/fnd.h>

void NNS_FndInitAllocatorForExpHeap(void *storage, void *heap, int alignment) {
    Allocator *allocator = storage;

    allocator->functions = &gExpHeapAllocatorFunctions;
    allocator->heap = heap;
    allocator->align = alignment;
    allocator->state = 0;
}
