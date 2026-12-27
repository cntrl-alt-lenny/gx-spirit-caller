extern void *NNS_SndArcGetSeqArcInfo(void *idx);
extern void *NNS_SndArcGetFileAddress(void *idx);
extern void *NNSi_SndSeqArcGetSeqInfo(void *result2, void *f);
extern int StartSeqArc(void *a, int idx, int c, int id, void *result3, void *result2, void *e,
    void *f);

int NNS_SndArcPlayerStartSeqArcEx(void *a, int b, int c, int d, void *e, void *f) {
    void *r1, *result2, *result3;

    r1 = NNS_SndArcGetSeqArcInfo(e);
    if (r1 == 0) {
        return 0;
    }
    result2 = NNS_SndArcGetFileAddress(*(void **)r1);
    if (result2 == 0) {
        return 0;
    }
    result3 = NNSi_SndSeqArcGetSeqInfo(result2, f);
    if (result3 == 0) {
        return 0;
    }
    if (d < 0) {
        d = *((unsigned char *)result3 + 8);
    }
    if (c < 0) {
        c = *(unsigned short *)((char *)result3 + 4);
    }
    if (b < 0) {
        b = *((unsigned char *)result3 + 9);
    }
    return StartSeqArc(a, b, c, d, result3, result2, e, f);
}
