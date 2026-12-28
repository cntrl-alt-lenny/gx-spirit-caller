/* NNSi_FndFinalizeHeap: takes a heap out of the list that it is in. */
#include <nnsys/fnd.h>

struct FndList;
extern struct FndList *FindListContainHeap(void *key);

void NNSi_FndFinalizeHeap(void *heap) {
    NNS_FndRemoveListObject(FindListContainHeap(heap), heap);
}
