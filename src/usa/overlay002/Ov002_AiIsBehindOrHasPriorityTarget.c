#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_prediction.h"

int Ov002_AiIsBehindOrHasPriorityTarget(Ov002Effect *effect) {
    if (Ov002_AiCompareBoards(effect->player) < 0) {
        return 1;
    }
    return Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 0) != 0;
}
