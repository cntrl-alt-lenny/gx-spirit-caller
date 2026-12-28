#include "ov002_core.h"
#include "../game/ov002_effect.h"

extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

int Ov002_CanActivateRemoveTwoForSummon(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_CanRemoveFromGrave(self->player, self->player) == 0) return 0;
    if (Ov002_CountListableCards(self->player, self->id, 0) < 2) return 0;
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) == 0) return 0;
    return Ov002_IsSummonTypeAndAttributeAllowed(self->player, 0x15be) != 0;
}
