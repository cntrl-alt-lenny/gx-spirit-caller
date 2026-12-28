#include "ov002_core.h"
#include "../game/ov002_effect.h"

extern int Ov002_CanRemoveFromGrave(int a, int b);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanActivateBookOfLife(Ov002Effect *self, Ov002Effect *arg1) {
    int b0 = self->player;
    if (Ov002_CanRemoveFromGrave(b0, 1 - b0) == 0) return 0;
    b0 = self->player;
    if (Ov002_CountListableCards(b0, self->id, 0) == 0) return 0;
    b0 = self->player;
    if (Ov002_CountListableCards(b0, self->id, 1) == 0) return 0;
    return Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1);
}
