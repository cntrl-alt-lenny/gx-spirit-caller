/* Heap_Finalise: minimal pass-through thunk to NNSi_FndFinalizeHeap. */

#include "../game/heap_ops.h"

void Heap_Finalise(void *p) {
    NNSi_FndFinalizeHeap(p);
}
