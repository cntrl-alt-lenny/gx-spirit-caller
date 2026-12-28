#include "../game/ov002_effect.h"

/* Require a copy in hand before checking for a free summon zone. */
typedef unsigned short u16;
extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateSummonWithSameIdInHand(Ov002Effect *self, Ov002Effect *arg) {
    if (Ov002_CountInHand(self->player, self->id) == 0) return 0;
    return Ov002_CanActivateSpecialSummonWithFreeZone(self, arg);
}
