#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_costs.h"

typedef unsigned short u16;

int Ov002_CanActivateDiscardSpellOrPlay(Ov002Effect *self, Ov002Effect *unused1) {
    if (Ov002_HasDiscardCostCards(self->player, 1, self->copy, 0, 1) != 0) {
        return 2;
    }
    return self->category == 0;
}
