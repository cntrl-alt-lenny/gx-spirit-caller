#include "game/ov002_effect.h"
#include "game/ov002_field_counts.h"

/* Needs a monster that can be tributed. */
int Ov002_CanActivateAxeOfDespair(Ov002Effect *effect) {
    return Ov002_CountTributableMonstersExcept(effect->player, ~0) != 0;
}
