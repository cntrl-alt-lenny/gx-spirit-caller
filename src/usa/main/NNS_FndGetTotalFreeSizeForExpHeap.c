#include "../game/library_objects.h"

int NNS_FndGetTotalFreeSizeForExpHeap(FndHeapHead *heap) {
    FndMBlock *n = ((FndExpHeapBody *)(heap + 1))->freeList.head;
    int sum = 0;

    if (n == 0) {
        return 0;
    }
    do {
        sum += n->size;
        n = n->next;
    } while (n != 0);
    return sum;
}
