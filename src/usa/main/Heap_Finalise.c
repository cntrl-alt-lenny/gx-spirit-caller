/* Heap_Finalise: minimal pass-through thunk to NNSi_FndFinalizeHeap. */

extern void NNSi_FndFinalizeHeap(void *heap);

void Heap_Finalise(void *p) {
    NNSi_FndFinalizeHeap(p);
}
