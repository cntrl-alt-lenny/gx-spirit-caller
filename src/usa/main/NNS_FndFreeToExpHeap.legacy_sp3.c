/* NNS_FndFreeToExpHeap: build a temp record from p - 0x10, add it to the lists at
 * o + 0x24 (RemoveMBlock on the second list, RecycleRegion on the first). */
#include "../game/library_objects.h"

typedef struct HeapRegion {
    unsigned int start, end;
} HeapRegion;
extern void GetRegionOfMBlock(HeapRegion *out, FndMBlock *block);
extern FndMBlock *RemoveMBlock(FndMBlockList *list, FndMBlock *block);
extern int RecycleRegion(FndMBlockList *list, HeapRegion *region);

void NNS_FndFreeToExpHeap(char *o, int p) {
    HeapRegion t;
    FndExpHeapBody *body = (FndExpHeapBody *)(o + 0x24);
    FndMBlock *block = (FndMBlock *)p - 1;

    GetRegionOfMBlock(&t, block);
    RemoveMBlock(&body->usedList, block);
    RecycleRegion(&body->freeList, &t);
}
