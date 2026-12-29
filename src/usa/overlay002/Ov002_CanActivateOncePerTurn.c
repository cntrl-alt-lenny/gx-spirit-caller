#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (Ov002_SlotHasEffect(effect->player, effect->slot, EFFECT_KEY_ONCE_PER_TURN) == 0) {
        return 1;
    }
    return 0;
}
