#include "../game/ov002_effect.h"

typedef unsigned short u16;

extern int Ov002_HasDiscardCostCards(int player, int count, int excludedCopy, int monstersOnly,
        int spellsOnly);

int Ov002_CanActivateDiscardSpellOrPlay(Ov002Effect *self, Ov002Effect *unused1) {
    if (Ov002_HasDiscardCostCards(self->player, 1, self->copy, 0, 1) != 0) return 2;
    return self->category == 0;
}
