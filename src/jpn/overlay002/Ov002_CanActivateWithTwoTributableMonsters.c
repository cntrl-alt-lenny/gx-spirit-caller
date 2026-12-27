#include "../game/ov002_effect_steps.h"

extern int Ov002_CountTributableMonstersExcept(unsigned int self, int excludeKey);

int Ov002_CanActivateWithTwoTributableMonsters(Ov002Effect *effect) {
    return Ov002_CountTributableMonstersExcept(effect->player, ~0) > 1;
}
