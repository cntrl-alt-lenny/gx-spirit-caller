typedef unsigned char u8;
struct R {
    char pad0[6];
    u8 f6;
    u8 f7;
};
struct H {
    char pad0[0x18];
    int f18;
};
extern void *NNSi_SndPlayerAllocSeqPlayer(void *list, int idx, int id);
extern void *NNSi_SndPlayerAllocHeap(int idx, void *n);
extern int NNSi_SndArcLoadBank(void *id, int flags, void *c, int d, int *out);
extern int NNSi_SndArcLoadSeq(int sequence, int flags, void *c, int d, struct H * *out);
extern void NNSi_SndPlayerFreeSeqPlayer(void *n);
extern void NNSi_SndPlayerStartSeq(void *n, void *p, int a, int b);
extern void NNS_SndPlayerSetInitialVolume(void *pp, int v);
extern void func_02087d44(void *pp, int v);
extern void NNS_SndPlayerSetSeqNo(void *o, int v);

int StartSeq(void *o, int idx, void *a2, int id, struct R * r, int a5) {
    struct H *h;
    int sp8;
    void *n = NNSi_SndPlayerAllocSeqPlayer(o, idx, id);
    void *q;

    if (n == 0) {
        return 0;
    }
    q = NNSi_SndPlayerAllocHeap(idx, n);
    if (NNSi_SndArcLoadBank(a2, 6, q, 0, &sp8) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(n);
        return 0;
    }
    if (NNSi_SndArcLoadSeq(a5, 1, q, 0, &h) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(n);
        return 0;
    }
    NNSi_SndPlayerStartSeq(n, (char *)h + h->f18, 0, sp8);
    NNS_SndPlayerSetInitialVolume(o, r->f6);
    func_02087d44(o, r->f7);
    NNS_SndPlayerSetSeqNo(o, a5);
    return 1;
}
