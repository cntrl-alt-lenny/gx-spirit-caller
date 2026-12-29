#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiUsesArmedDragonLV5(Ov002Effect *effect) {
    return Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 1) != 0;
}
