/* AllocatorAllocForExpHeap: the allocator's function for getting memory: takes it from its heap. */
#include <nnsys/fnd_heap.h>

#include "../game/exp_heap_allocator.h"

void *AllocatorAllocForExpHeap(Allocator *allocator, int size) {
    return NNS_FndAllocFromExpHeapEx(allocator->heap, size, allocator->align);
}
