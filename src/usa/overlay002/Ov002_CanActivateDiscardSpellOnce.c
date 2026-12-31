#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_costs.h"

typedef unsigned short u16;
int Ov002_CanActivateDiscardSpellOnce(Ov002Effect *self, Ov002Effect *arg) {
    if (Ov002_HasDiscardCostCards(self->player, 1, self->copy, 0, 1) == 0) {
        return 0;
    }
    return Ov002_CanActivateOncePerTurn(self, arg);
}
