/* NNS_FndDestroyFrmHeap: minimal pass-through thunk to NNSi_FndFinalizeHeap. */

extern void NNSi_FndFinalizeHeap(void *p);

void NNS_FndDestroyFrmHeap(void *p) {
    NNSi_FndFinalizeHeap(p);
}
