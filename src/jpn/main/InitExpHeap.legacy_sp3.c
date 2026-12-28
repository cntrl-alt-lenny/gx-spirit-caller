#include "../game/library_objects.h"

extern void NNSi_FndInitHeapHead(FndHeapHead *heap,int tag, void *start, void *end,
    unsigned short flags);
extern FndMBlock *InitMBlock(void **region, int signature);

/* Makes [heap, end) an exp heap with one free block. */
void *InitExpHeap(FndHeapHead *heap, void *end, unsigned short flags) {
    FndExpHeapBody *body = (FndExpHeapBody *)(heap + 1);

    NNSi_FndInitHeapHead(heap, FND_EXPHEAP_SIGNATURE, body + 1, end, flags);

    body->groupId = 0;
    body->allocMode = 0;
    body->allocMode = (short)(body->allocMode & ~1);

    void *region[2]; /* start, end */
    region[0] = heap->start;
    region[1] = heap->end;

    FndMBlock *block = InitMBlock(region, FND_MBLOCK_FREE);

    body->freeList.head = block;
    body->freeList.tail = block;
    body->usedList.head = 0;
    body->usedList.tail = 0;
    return heap;
}
