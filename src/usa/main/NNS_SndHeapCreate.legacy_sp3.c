/* NNS_SndHeapCreate: buffer-pool allocator initializer. Aligns `ptr` up to
 * a 4-byte boundary, verifies at least 0x10 bytes remain before `ptr +
 * size`, carves a sub-heap via NNS_FndCreateFrmHeapEx over the remainder, then
 * registers it via InitHeap. Returns the aligned base pointer on
 * success, or 0 on any failure (rolling back via NNS_FndDestroyFrmHeap if the
 * heap was created but registration failed). Mechanically guard-chain
 * shaped (three sequential bail-out checks) but functionally an
 * allocator-lifecycle routine, not a plain guard chain.
 */
extern void *NNS_FndCreateFrmHeapEx(void *base, int size, int flags);
extern int InitHeap(void *pool, void *heap);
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

    if (InitHeap(aligned, heap) != 0) {
        return aligned;
    }

    NNS_FndDestroyFrmHeap(heap);
    return 0;
}
