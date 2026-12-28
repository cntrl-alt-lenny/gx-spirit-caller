#include "../game/ov002_effect.h"
#include "ov002_core.h"

typedef int (*Fn1)(int);

extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanReviveWaterDragonMaterials(Ov002Effect *self, Ov002Effect *unused1) {
    if (Ov002_CountFreeMonsterZonesFor(self, self->player) < 3) return 0;
    if (((Fn1)Ov002_CanSpecialSummon)(self->player) == 0) return 0;
    if (Ov002_CountListableCards(self->player, self->id, 0x194f) < 2) return 0;
    return Ov002_CountListableCards(self->player, self->id, 0x1950) >= 1;
}
