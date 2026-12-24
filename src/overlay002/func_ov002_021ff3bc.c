typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff3bc;

extern int Ov002_CountFreeMonsterZonesFor(S021ff3bc *, int);
extern int Ov002_CanSpecialSummon(int a);

int func_ov002_021ff3bc(S021ff3bc *p, int unused1) {
    int xorbit = p->bit0 ^ p->bit14;
    if (Ov002_CountFreeMonsterZonesFor(p, xorbit) == 0) {
        return 0;
    }
    return Ov002_CanSpecialSummon(xorbit) != 0;
}
