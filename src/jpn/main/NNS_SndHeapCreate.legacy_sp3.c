/* Align the start of the heap to four bytes before checking the remaining space. */
extern void *NNS_FndCreateFrmHeapEx(void *start, unsigned int len, unsigned short flags);
struct SndHeap;
extern int InitHeap(struct SndHeap *pool, void *heap);
extern void NNS_FndDestroyFrmHeap(void *heap);

void *NNS_SndHeapCreate(char *ptr, int size) {
    char *end = ptr + size;
    char *aligned = (char *)(((int)ptr + 3) & ~3);
    unsigned int avail;
    void *heap;

    if (aligned > end) {
        return 0;
    }

    avail = end - aligned;
    if (avail < 0x10) {
        return 0;
    }

    heap = NNS_FndCreateFrmHeapEx(aligned + 0x10, avail - 0x10, 0);
    if (heap == 0) {
        return 0;
    }

    if (InitHeap((struct SndHeap *)aligned, heap) != 0) {
        return aligned;
    }

    NNS_FndDestroyFrmHeap(heap);
    return 0;
}
