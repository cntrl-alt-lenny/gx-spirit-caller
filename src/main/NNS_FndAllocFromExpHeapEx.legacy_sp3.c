/* A negative alignment requests a block from the end of the heap. */
extern void *AllocFromHead_expheap(void *, int size, int align);
extern void *AllocFromTail_expheap(void *h, unsigned int size, unsigned int align);

void *NNS_FndAllocFromExpHeapEx(void *heap, int requested, int align) {
    int size = requested;

    if (size == 0) {
        size = 1;
    }
    size = (size + 3) & ~3;
    if (align >= 0) {
        return AllocFromHead_expheap(heap, size, align);
    } else {
        return AllocFromTail_expheap(heap, size, -align);
    }
}
