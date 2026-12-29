#include "../game/ov002_effect.h"
#include "../game/ov002_costs.h"

typedef unsigned short u16;

int Ov002_CanActivateFinalDestiny(Ov002Effect *self) {
    return Ov002_HasDiscardCostCards(self->player, 5, self->copy, 0, 0) != 0;
}
