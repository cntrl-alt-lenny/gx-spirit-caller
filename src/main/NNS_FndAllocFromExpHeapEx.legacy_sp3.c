extern void *AllocFromHead_expheap(void *, int, int);
extern void *AllocFromTail_expheap(void *, int, int);

void *NNS_FndAllocFromExpHeapEx(void *p, int a1, int a2) {
    int size = a1;

    if (size == 0) {
        size = 1;
    }
    size = (size + 3) & ~3;
    if (a2 >= 0) {
        return AllocFromHead_expheap(p, size, a2);
    } else {
        return AllocFromTail_expheap(p, size, -a2);
    }
}
