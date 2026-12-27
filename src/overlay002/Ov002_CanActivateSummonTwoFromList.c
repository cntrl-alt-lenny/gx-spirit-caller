/* Ov002_CanActivateSummonTwoFromList: C-39d Ov002_CanSpecialSummon predicate — three guards on self->f2.bit0:
 * require Ov002_CanSpecialSummon(bit0), require Ov002_CountFreeMonsterZones(bit0) >= 2, then report
 * Ov002_CountListableCards(bit0, self->f0, 0) >= 2. */

struct Func02205278F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct Func02205278Self {
    unsigned short f0;
    struct Func02205278F2 f2;
};

extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountFreeMonsterZones(int bit);
extern int Ov002_CountListableCards(unsigned int player, unsigned int card, int filter);

int Ov002_CanActivateSummonTwoFromList(struct Func02205278Self *self) {
    if (Ov002_CanSpecialSummon(self->f2.bit0) == 0)
        return 0;
    if (Ov002_CountFreeMonsterZones(self->f2.bit0) < 2)
        return 0;
    return Ov002_CountListableCards(self->f2.bit0, self->f0, 0) >= 2;
}
