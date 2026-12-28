#include "../game/ov002_effect.h"


extern int Ov002_CanSpecialSummon(int player);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanActivateSummonTwoFromList(Ov002Effect *self) {
    if (Ov002_CanSpecialSummon(self->player) == 0)
        return 0;
    if (Ov002_CountFreeMonsterZones(self->player) < 2)
        return 0;
    return Ov002_CountListableCards(self->player, self->id, 0) >= 2;
}
