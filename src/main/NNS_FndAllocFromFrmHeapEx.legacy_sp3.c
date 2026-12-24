extern void *AllocFromHead_frmheap(void *, int, int);
extern void *AllocFromTail_frmheap(void *, int, int);

void *NNS_FndAllocFromFrmHeapEx(char *p, int a1, int a2) {
    int size = a1;
    char *q = p + 0x24;

    if (size == 0) {
        size = 1;
    }
    size = (size + 3) & ~3;
    if (a2 >= 0) {
        return AllocFromHead_frmheap(q, size, a2);
    } else {
        return AllocFromTail_frmheap(q, size, -a2);
    }
}
