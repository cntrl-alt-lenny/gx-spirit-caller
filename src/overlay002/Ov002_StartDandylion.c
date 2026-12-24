/* Ov002_StartDandylion: Ov002_CanSpecialSummon predicate keyed on bit14 ^ bit0 — require
 * Ov002_CountFreeMonsterZonesFor(self, key) >= 2, then report Ov002_CanSpecialSummon(key) nonzero.
 * */

struct Func021fb138F2 {
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short rest : 1;
};

struct Func021fb138Self {
    unsigned short pad0;
    struct Func021fb138F2 f2;
};

extern int Ov002_CountFreeMonsterZonesFor(struct Func021fb138Self *self, int key);
extern int Ov002_CanSpecialSummon(int a);

int Ov002_StartDandylion(struct Func021fb138Self *self) {
    int key = self->f2.bit0 ^ self->f2.bit14;
    if (Ov002_CountFreeMonsterZonesFor(self, key) < 2)
        return -1;
    if (Ov002_CanSpecialSummon(key) != 0)
        return 1;
    return -1;
}
