#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateWithOtherHandCard(Ov002Effect *effect) {
    return Ov002_CountHandExceptSource(effect, effect->player) > 0;
}
