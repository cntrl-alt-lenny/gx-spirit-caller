#include "../game/ov002_effect.h"

typedef unsigned short u16;
extern int Ov002_HasDiscardCostCards(int player, int count, int excludedCopy, int monstersOnly,
        int spellsOnly);
extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);
int Ov002_CanActivateDiscardSpellOnce(Ov002Effect *self, Ov002Effect *arg) {
    if (Ov002_HasDiscardCostCards(self->player, 1, self->copy, 0, 1) == 0) return 0;
    return Ov002_CanActivateOncePerTurn(self, arg);
}
