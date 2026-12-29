/* The "free" function of an allocator (gExpHeapAllocatorFunctions). */
#include <nnsys/fnd_heap.h>

#include "../game/exp_heap_allocator.h"

void AllocatorFreeForExpHeap(Allocator *allocator, void *block) {
    NNS_FndFreeToExpHeap(allocator->heap, block);
}
