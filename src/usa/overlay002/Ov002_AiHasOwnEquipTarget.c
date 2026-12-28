#include "../game/ov002_ai.h"

extern int Ov002_AiPickEquipTarget(Ov002Effect *effect, int player, int exclude, int allowFallback);

int Ov002_AiHasOwnEquipTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    return Ov002_AiPickEquipTarget(effect, effect->player, ~0, 0) >= 0;
}
