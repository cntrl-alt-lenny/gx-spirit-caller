#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiUsesArmedDragonLV10(Ov002Effect *effect) {
    if (Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 1) != 0) {
        return 1;
    }
    return Ov002_CountFittingSlotsOf(effect, 1 - effect->player) > 1;
}
