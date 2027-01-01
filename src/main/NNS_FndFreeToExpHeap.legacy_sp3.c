/* Gives a block back to the heap. `block` is the memory itself; its header lies in front of it. */
#include "game/heap_region.h"
#include "game/heap_ops.h"
#include "game/library_objects.h"

extern void GetRegionOfMBlock(HeapRegion *out, FndMBlock *block);
extern int RecycleRegion(FndMBlockList *list, HeapRegion *region);

void NNS_FndFreeToExpHeap(char *heap, int block) {
    HeapRegion region;
    FndExpHeapBody *body = (FndExpHeapBody *)(heap + sizeof(FndHeapHead));
    FndMBlock *header = (FndMBlock *)block - 1;

    GetRegionOfMBlock(&region, header);
    RemoveMBlock(&body->usedList, header);
    RecycleRegion(&body->freeList, &region);
}
