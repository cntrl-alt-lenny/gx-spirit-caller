#include "ov002_core.h"

typedef int (*Fn1)(int);

extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanReviveWaterDragonMaterials(struct Ov002Self *self, void *unused1) {
    if (Ov002_CountFreeMonsterZonesFor(self, self->b0) < 3) return 0;
    if (((Fn1)Ov002_CanSpecialSummon)(self->b0) == 0) return 0;
    if (Ov002_CountListableCards(self->b0, self->f0, 0x194f) < 2) return 0;
    return Ov002_CountListableCards(self->b0, self->f0, 0x1950) >= 1;
}
