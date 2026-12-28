struct FndHeapHead;
extern void FreeHead(struct FndHeapHead *heap);
extern void FreeTail(struct FndHeapHead *heap);

void NNS_FndFreeToFrmHeap(void *p, int flags) {
    if (flags & 1) {
        FreeHead(p);
    }
    if (flags & 2) {
        FreeTail(p);
    }
}
