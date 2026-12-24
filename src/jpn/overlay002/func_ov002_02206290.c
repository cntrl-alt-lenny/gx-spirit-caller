typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short f1 : 5;
    unsigned short pad6 : 8;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S02206380;

extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_021b9d20(int, int);
extern int func_ov002_021f40a4(S02206380 *);
extern int Ov002_CanTribute(int, int, int);
extern int Ov002_CountFreeMonsterZonesFor(S02206380 *, int);
extern int Ov002_IsZoneUsable(int, int);

int func_ov002_02206290(S02206380 *p) {
    int x = p->bit0 ^ p->bit14;
    int n;
    if (Ov002_CanSpecialSummon(x) == 0) {
        return 0;
    }
    n = func_ov002_021b9d20(p->bit0, p->f1);
    if (n < func_ov002_021f40a4(p)) {
        return 0;
    }
    if (Ov002_CanTribute(x, p->bit0, p->f1) == 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZonesFor(p, x) != 0 || (x == p->bit0 && Ov002_IsZoneUsable(p->bit0, p->f1) != 0)) {
        return 1;
    }
    return 0;
}
