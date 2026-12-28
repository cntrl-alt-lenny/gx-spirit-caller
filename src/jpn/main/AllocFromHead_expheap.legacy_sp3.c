#include "../game/library_objects.h"

extern void *Heap_AllocateFromBlock(FndExpHeapBody *heap, FndMBlock *block, unsigned int address,
    unsigned int size, unsigned short flag);

/* Searches the free list from its head for a block that holds `size` bytes at a multiple of
 * `alignment`: the first one when bit 0 of allocMode is clear, else the smallest, stopping at one
 * of exactly that size. Returns the address, or 0. */
void *AllocFromHead_expheap(FndHeapHead *heap, unsigned int size, unsigned int alignment) {
    FndExpHeapBody *body = (FndExpHeapBody *)(heap + 1);
    int firstFit = (unsigned short)(body->allocMode & 1) == 0;
    FndMBlock *best = 0;
    FndMBlock *block;
    unsigned int bestSize = 0xffffffff;
    unsigned int bestStart = 0;

    block = body->freeList.head;
    if (block != 0) {
        unsigned int alignMask = alignment - 1;

        alignment = ~alignMask;
        do {
            unsigned int base = (unsigned int)(block + 1);
            unsigned int start = (alignMask + base) & alignment;
            unsigned int blockSize = block->size;

            if (blockSize >= size + (start - base) && bestSize > blockSize) {
                best = block;
                bestSize = blockSize;
                bestStart = start;
                if (firstFit) {
                    break;
                }
                if (blockSize == size) {
                    break;
                }
            }
            block = block->next;
        } while (block != 0);
    }
    if (best == 0) {
        return 0;
    }
    return Heap_AllocateFromBlock(body, best, bestStart, size, 0);
}
