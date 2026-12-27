extern int NNS_SndArcGetFileSize(int idx);
extern int NNS_SndHeapAlloc(int self, int size, int b, int c, int d);
extern int NNS_SndArcReadFile(int idx, int dst, int n, int off);
extern void DC_StoreRange(int p, int n);

int NNSi_SndArcLoadFile(int a0, int a1, int a2, int a3, int a4) {
    int n;
    int p;

    n = NNS_SndArcGetFileSize(a0);
    if (n == 0) {
        return 0;
    }
    if (a4 == 0) {
        return 0;
    }
    p = NNS_SndHeapAlloc(a4, n + 0x20, a1, a2, a3);
    if (p == 0) {
        return 0;
    }
    if (n != NNS_SndArcReadFile(a0, p, n, 0)) {
        return 0;
    }
    DC_StoreRange(p, n);
    return p;
}
