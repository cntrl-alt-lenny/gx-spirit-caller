#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateWithTwoListableCards(Ov002Effect *effect) {
    return Ov002_CountListableCards(effect->player, effect->id, 0) >= 2;
}
