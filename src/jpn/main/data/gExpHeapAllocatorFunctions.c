#include "../../game/exp_heap_allocator.h"

const ExpHeapAllocatorFunctions gExpHeapAllocatorFunctions = {
    AllocatorAllocForExpHeap, AllocatorFreeForExpHeap,
};
