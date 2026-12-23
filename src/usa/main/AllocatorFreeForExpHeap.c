/* AllocatorFreeForExpHeap: thunk — `NNS_FndFreeToExpHeap(*(int *)(p + 0x4))`. */

extern int NNS_FndFreeToExpHeap(int v);

int AllocatorFreeForExpHeap(int *p) {
    return NNS_FndFreeToExpHeap(*(int *)((char *)p + 0x4));
}
