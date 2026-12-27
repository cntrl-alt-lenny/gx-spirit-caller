extern void NNSi_FndFinalizeHeap(void *heap);

void NNS_FndDestroyFrmHeap(void *p) {
    NNSi_FndFinalizeHeap(p);
}
