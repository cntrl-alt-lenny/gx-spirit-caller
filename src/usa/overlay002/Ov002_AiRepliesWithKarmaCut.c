#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_prediction.h"

int Ov002_AiRepliesWithKarmaCut(Ov002Effect *effect) {
    if (Ov002_AiHasDiscardCandidate(effect->player) == 0) {
        return 0;
    }
    if (Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 0) != 0) {
        return 1;
    }
    return Ov002_AiCompareBoards(effect->player) < 0 ? 1 : 0;
}
