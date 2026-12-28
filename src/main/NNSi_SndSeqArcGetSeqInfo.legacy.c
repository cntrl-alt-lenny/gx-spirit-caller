typedef struct Obj {
    char pad0[0x1c];
    unsigned int count;
} Obj;

void *NNSi_SndSeqArcGetSeqInfo(void *seqArc, int index) {
    char *base;
    int off;
    char *p;

    if (index < 0) {
        return 0;
    }
    if ((unsigned int)index >= ((Obj *)seqArc)->count) {
        return 0;
    }
    off = index * 12;
    base = (char *)seqArc + 0x20;
    p = base + off;
    if (*(int *)p == -1) {
        p = 0;
    }
    return p;
}
