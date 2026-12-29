#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_field_counts.h"

int Ov002_CanActivateWithTributableMonster(Ov002Effect *effect) {
    return Ov002_CountTributableMonstersExcept(effect->player, ~0) > 0;
}
