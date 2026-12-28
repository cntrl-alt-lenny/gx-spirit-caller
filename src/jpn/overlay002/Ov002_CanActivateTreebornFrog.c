#include "../game/ov002_effect.h"

/* Require an empty spell and trap row and no face-up copy before checking the summon zone. */

extern int Ov002_CountSpellsAndTraps(int bit);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateTreebornFrog(Ov002Effect *self, Ov002Effect *arg1) {
    if (Ov002_CountSpellsAndTraps(self->player) != 0)
        return 0;
    if (Ov002_CountFaceUpCardsOf(self->player, self->id) != 0)
        return 0;
    return Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1);
}
