#include "../game/heap_ops.h"
#include "../game/library_objects.h"

/* A negative alignment requests a block from the end of the heap. */

void *NNS_FndAllocFromFrmHeapEx(char *heap, int requested, int align) {
    int size = requested;
    FndFrmHeapBody *q = (FndFrmHeapBody *)(heap + 0x24);

    if (size == 0) {
        size = 1;
    }
    size = (size + 3) & ~3;
    if (align >= 0) {
        return AllocFromHead_frmheap(q, size, align);
    } else {
        return AllocFromTail_frmheap(q, size, -align);
    }
}
