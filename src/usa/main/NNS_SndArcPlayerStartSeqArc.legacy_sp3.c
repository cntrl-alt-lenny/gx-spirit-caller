extern void **NNS_SndArcGetSeqArcInfo(void *idx);
extern void *NNS_SndArcGetFileAddress(void *idx);
extern char *NNSi_SndSeqArcGetSeqInfo(void *r4, int index);
extern int StartSeqArc(void *a0, int idx, int f4, int id, void *p, void *r4, void *a1, int a2);

int NNS_SndArcPlayerStartSeqArc(void *handle, void *archive, int sound) {
    void **tmp = NNS_SndArcGetSeqArcInfo(archive);
    if (tmp == 0) {
        return 0;
    }
    void *x = NNS_SndArcGetFileAddress(*tmp);
    if (x == 0) {
        return 0;
    }
    char *p = NNSi_SndSeqArcGetSeqInfo(x, sound);
    if (p == 0) {
        return 0;
    }
    return StartSeqArc(handle, *(unsigned char *)(p + 9), *(unsigned short *)(p + 4),
                          *(unsigned char *)(p + 8), p, x, archive, sound);
}
