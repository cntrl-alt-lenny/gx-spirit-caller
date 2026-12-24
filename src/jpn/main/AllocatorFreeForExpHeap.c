/* AllocatorFreeForExpHeap: the "free" function of an allocator (data_020bedb0). Its heap is at 4. */
#include <nnsys/fnd_heap.h>

void AllocatorFreeForExpHeap(void *allocator, void *block) {
    NNS_FndFreeToExpHeap(*(void **)((char *)allocator + 0x4), block);
}
