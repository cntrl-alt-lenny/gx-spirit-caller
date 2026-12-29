/* NNSi_FndFinalizeHeap: takes a heap out of the list that it is in. */
#include "../game/heap_ops.h"
#include <nnsys/fnd.h>

struct FndList;

void NNSi_FndFinalizeHeap(void *heap) {
    NNS_FndRemoveListObject(FindListContainHeap(heap), heap);
}
