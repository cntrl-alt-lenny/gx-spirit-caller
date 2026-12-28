#include "../game/ov002_effect_steps.h"

int Ov002_CanActivateWithTwoOrMoreListableCards(Ov002Effect *effect) {
    return Ov002_CountListableCards(effect->player, effect->id, 0) >= 2;
}
