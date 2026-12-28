#include "../game/ov002_effect_steps.h"

extern int Ov002_StartOptionalActivation(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_StartOptionalExtraAttack(Ov002Effect *effect, Ov002Effect *previous) {
    int result = Ov002_StartOptionalActivation(effect, previous);

    if (result == 1) {
        Ov002_QueueAddSlotEffect(effect->player, effect->slot, EFFECT_KEY_EXTRA_ATTACK, 2, 0);
    }
    return result;
}
