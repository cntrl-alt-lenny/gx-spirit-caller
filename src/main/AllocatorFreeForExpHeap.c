/* The "free" function of an allocator (gExpHeapAllocatorFunctions). */
#include <nnsys/fnd_heap.h>

/* The start of an allocator. */
typedef struct {
    const void *functions;
    void *heap; /* 0x4 */
} Allocator;

void AllocatorFreeForExpHeap(void *allocator, void *block) {
    NNS_FndFreeToExpHeap(((Allocator *)allocator)->heap, block);
}
