#include "../game/ov002_effect_steps.h"

int Ov002_StartMarkSelfSetThisTurn(Ov002Effect *effect) {
    Ov002_QueueAddSlotEffect(effect->player, effect->slot, EFFECT_KEY_SET_SELF, 1, 0);
    return 1;
}
