/* Ov002_CanActivateDesFrog: guard on Ov002_CanActivateSpecialSummonWithFreeZone(self); if
 * cf09c[player]==0, run Ov002_GetCardListArgument/Ov002_CountListableCards and bail if that
 * fails; finally return Ov002_CountInGrave(player, 0x1919) != 0. */
#include "ov002_core.h"

extern int Ov002_GetCardListArgument(struct Ov002Self *self);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern int Ov002_CountInGrave(int side, unsigned int id);

int Ov002_CanActivateDesFrog(struct Ov002Self *self, int arg1) {
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) == 0)
        return 0;
    if (*(int *)((char *)data_ov002_022cf09c + (self->b0 & 1) * 0x868) == 0) {
        int result = Ov002_GetCardListArgument(self);
        if (Ov002_CountListableCards(self->b0, self->f0, result) == 0)
            return 0;
    }
    if (Ov002_CountInGrave(self->b0, 0x1919) == 0)
        return 0;
    return 1;
}
