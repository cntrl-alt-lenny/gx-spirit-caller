typedef unsigned char u8;
struct R {
    int f0;
    char pad4[2];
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
extern void NNSi_SndPlayerFreeSeqPlayer(void *n);
extern void NNSi_SndPlayerStartSeq(void *n, void *p, int a, int b);
extern void NNS_SndPlayerSetInitialVolume(void *pp, int v);
extern void func_02087e2c(void *pp, int v);
extern void NNS_SndPlayerSetSeqArcNo(void *o, int a, int b);

int StartSeqArc(void *o, int idx, void *a2, int id, struct R * r, struct H * h, int a6, int a7) {
    int sp4;
    void *n = NNSi_SndPlayerAllocSeqPlayer(o, idx, id);

    if (n == 0) {
        return 0;
    }
    if (NNSi_SndArcLoadBank(a2, 6, NNSi_SndPlayerAllocHeap(idx, n), 0, &sp4) != 0) {
        NNSi_SndPlayerFreeSeqPlayer(n);
        return 0;
    }
    NNSi_SndPlayerStartSeq(n, (char *)h + h->f18, r->f0, sp4);
    NNS_SndPlayerSetInitialVolume(o, r->f6);
    func_02087e2c(o, r->f7);
    NNS_SndPlayerSetSeqArcNo(o, a6, a7);
    return 1;
}
