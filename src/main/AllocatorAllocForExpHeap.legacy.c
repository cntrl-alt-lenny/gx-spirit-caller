/* AllocatorAllocForExpHeap: the allocator's function for getting memory: takes it from its heap. */
#include <nnsys/fnd_heap.h>

typedef struct {
    void *functions;
    void *heap;
    int align;
} Allocator;

void *AllocatorAllocForExpHeap(Allocator *allocator, int size) {
    return NNS_FndAllocFromExpHeapEx(allocator->heap, size, allocator->align);
}
