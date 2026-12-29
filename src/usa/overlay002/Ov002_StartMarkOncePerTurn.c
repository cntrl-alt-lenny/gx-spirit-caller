#include "../game/ov002_effect_steps.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartMarkOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    Ov002_QueueAddSlotEffect(effect->player, effect->slot, EFFECT_KEY_ONCE_PER_TURN, 2, 0);
    return 1;
}
