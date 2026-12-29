#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiHasOwnEquipTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    return Ov002_AiPickEquipTarget(effect, effect->player, ~0, 0) >= 0;
}
