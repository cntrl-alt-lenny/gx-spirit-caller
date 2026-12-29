#include "../game/ov002_effect_steps.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateWithTwoTributableMonsters(Ov002Effect *effect) {
    return Ov002_CountTributableMonstersExcept(effect->player, ~0) > 1;
}
