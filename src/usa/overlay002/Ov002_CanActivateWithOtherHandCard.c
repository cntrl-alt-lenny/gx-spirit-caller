#include "../game/ov002_effect_steps.h"

extern int Ov002_CountHandExceptSource(Ov002Effect *, int bit0);

int Ov002_CanActivateWithOtherHandCard(Ov002Effect *effect) {
    return Ov002_CountHandExceptSource(effect, effect->player) > 0;
}
