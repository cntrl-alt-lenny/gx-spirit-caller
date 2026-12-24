/* NNSi_FndFinalizeHeap: takes a heap out of the list that it is in. */
#include <nnsys/fnd.h>

extern void *FindListContainHeap(void *heap);

void NNSi_FndFinalizeHeap(void *heap) {
    NNS_FndRemoveListObject(FindListContainHeap(heap), heap);
}
