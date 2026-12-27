#include "../game/ov002_effect_steps.h"

extern int Ov002_CountMonstersInHand(unsigned int idx);

int Ov002_CanActivateWithMonsterInHand(Ov002Effect *effect) {
    return Ov002_CountMonstersInHand(effect->player) > 0;
}
