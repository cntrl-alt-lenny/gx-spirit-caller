extern void **NNS_SndArcGetSeqArcInfo(void *a1);
extern void *NNS_SndArcGetFileAddress(void *x);
extern char *NNSi_SndSeqArcGetSeqInfo(void *r4, int index);
extern int StartSeqArc(void *a0, int f9, int f4, int f8, void *p, void *r4, void *a1, int a2);

int NNS_SndArcPlayerStartSeqArc(void *a0, void *a1, int a2) {
    void **tmp = NNS_SndArcGetSeqArcInfo(a1);
    if (tmp == 0) {
        return 0;
    }
    void *x = NNS_SndArcGetFileAddress(*tmp);
    if (x == 0) {
        return 0;
    }
    char *p = NNSi_SndSeqArcGetSeqInfo(x, a2);
    if (p == 0) {
        return 0;
    }
    return StartSeqArc(a0, *(unsigned char *)(p + 9), *(unsigned short *)(p + 4),
                          *(unsigned char *)(p + 8), p, x, a1, a2);
}
