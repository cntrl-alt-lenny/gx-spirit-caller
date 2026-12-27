#include "../game/ov002_effect_steps.h"

int func_ov002_02206ef4(Ov002Effect *effect) {
    return Ov002_CountListableCards(effect->player, effect->id, 0) >= 2;
}
