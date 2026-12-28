#include "../game/library_objects.h"

extern int Runtime_AbsoluteInt(int x);
unsigned Heap_GetLargestAlignedSpace(FndHeapHead *heap, int alignment) {
    unsigned align = Runtime_AbsoluteInt(alignment);
    unsigned best = 0;
    unsigned offset = 0xffffffff;
    FndMBlock *n = ((FndExpHeapBody *)(heap + 1))->freeList.head;
    if (n != 0) {
        unsigned size;
        unsigned adjustment = align - 1;
        unsigned mask = ~adjustment;
        do {
            unsigned base = (unsigned)n + 0x10;
            unsigned start = mask & (adjustment + base);
            unsigned end = n->size + base;
            if (start < end) {
                size = end - start;
                unsigned skip = start - base;
                if (best < size || (best == size && offset > skip)) {
                    best = size;
                    offset = skip;
                }
            }
            n = n->next;
        } while (n != 0);
    }
    return best;
}



