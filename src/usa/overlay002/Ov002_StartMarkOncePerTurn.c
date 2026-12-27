#include "../game/ov002_effect_steps.h"

int Ov002_StartMarkOncePerTurn(Ov002Effect *effect, int unusedPrevious) {
    Ov002_QueueAddSlotEffect(effect->player, effect->slot, EFFECT_KEY_ONCE_PER_TURN, 2, 0);
    return 1;
}
