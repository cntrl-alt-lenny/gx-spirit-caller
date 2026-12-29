#include "../game/ov002_effect.h"
#include "../game/ov002_card_search.h"

int Ov002_CanActivateDealOfPhantom(Ov002Effect *self) {
    return Ov002_CountMonstersInGrave(self->player) > 0;
}
