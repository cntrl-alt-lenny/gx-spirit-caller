extern void NNS_SndHeapClear(void *p);
extern void NNS_FndDestroyFrmHeap(int x);

void NNS_SndHeapDestroy(int *p) {
    NNS_SndHeapClear(p);
    NNS_FndDestroyFrmHeap(*p);
}
