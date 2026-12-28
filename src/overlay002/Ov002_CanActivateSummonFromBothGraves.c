struct Ov002SelfLocal { unsigned short f0; unsigned short b0 : 1; };

extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov002_CountListableCards(int player, int card, int filter);

struct Ov002Effect;
int Ov002_CanActivateSummonFromBothGraves(struct Ov002SelfLocal *self, struct Ov002Effect *unused1) {
    int i;
    if (Ov002_CanSpecialSummon(self->b0) == 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        if (Ov002_CountFreeMonsterZonesFor(self, i) == 0) {
            return 0;
        }
        if (Ov002_CountListableCards(i, self->f0, 0) == 0) {
            return 0;
        }
    }
    return 1;
}
