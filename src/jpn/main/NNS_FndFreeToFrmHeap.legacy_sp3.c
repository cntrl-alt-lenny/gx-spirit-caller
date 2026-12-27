extern void FreeHead(void *p);
extern void FreeTail(void *list);

void NNS_FndFreeToFrmHeap(void *p, int flags) {
    if (flags & 1) {
        FreeHead(p);
    }
    if (flags & 2) {
        FreeTail(p);
    }
}
