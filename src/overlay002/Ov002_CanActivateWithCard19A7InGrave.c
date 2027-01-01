#include "game/ov002_effect.h"
#include "game/ov002_card_search.h"

int Ov002_CanActivateWithCard19A7InGrave(Ov002Effect *effect) {
    return Ov002_CountInGraveByExactId(effect->player, 0x19a7) != 0;
}
