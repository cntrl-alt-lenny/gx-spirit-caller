#include "../game/ov002_effect_steps.h"

int Ov002_StartMarkOnceWhileFaceUp(Ov002Effect *effect) {
    Ov002_QueueAddSlotEffect(effect->player, effect->slot, EFFECT_KEY_ONCE_FACE_UP, 3, 0);
    return 1;
}
