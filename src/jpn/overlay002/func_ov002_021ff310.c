typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff400;

extern int Ov002_CountFreeMonsterZonesFor(S021ff400 *, int);
extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_0223f5dc(S021ff400 *);
extern int Ov002_CountListableCards(int, unsigned short, int);

int func_ov002_021ff310(S021ff400 *p, int unused1) {
    int xorbit;
    int callresult;
    xorbit = p->bit0 ^ p->bit14;
    if (Ov002_CountFreeMonsterZonesFor(p, xorbit) == 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(xorbit) == 0) {
        return 0;
    }
    callresult = func_ov002_0223f5dc(p);
    return Ov002_CountListableCards(xorbit, p->w0, callresult) != 0;
}
