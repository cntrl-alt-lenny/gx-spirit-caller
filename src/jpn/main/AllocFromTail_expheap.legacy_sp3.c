/* AllocFromTail_expheap: best-fit search of the free list at h + 0x24 for a block
 * able to hold size bytes ending on an align boundary; first fit when the
 * pool's flag bit 0 is clear, and an exact fit stops the search. */
#include "../game/library_objects.h"

extern void *Heap_AllocateFromBlock(FndExpHeapBody *heap, FndMBlock *block, unsigned int address,
    unsigned int size, unsigned short flag);

void *AllocFromTail_expheap(char *h, unsigned int size, unsigned int align) {
    FndExpHeapBody *p = (FndExpHeapBody *)(h + 0x24);
    int first_fit = (unsigned short)(p->allocMode & 1) == 0;
    FndMBlock *best = 0;
    FndMBlock *n;
    unsigned int best_size = 0xffffffff;
    unsigned int best_addr = 0;

    for (n = p->freeList.tail; n != 0; n = n->prev) {
        unsigned int base = (unsigned int)(n + 1);
        unsigned int nsize = n->size;
        unsigned int cand = (nsize + base - size) & ~(align - 1);

        if ((int)(cand - base) < 0) {
            continue;
        }
        if (best_size <= nsize) {
            continue;
        }
        best = n;
        best_size = nsize;
        best_addr = cand;
        if (first_fit) {
            break;
        }
        if (nsize == size) {
            break;
        }
    }
    if (best == 0) {
        return 0;
    }
    return Heap_AllocateFromBlock(p, best, best_addr, size, 1);
}
