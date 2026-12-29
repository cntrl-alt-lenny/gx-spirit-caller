#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiRepliesWithNonAggressionArea(Ov002Effect *effect) {
    if (Ov002_AiHasDiscardCandidate(effect->player) == 0) {
        return 0;
    }
    if (Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 0) != 0) {
        return 0;
    }
    return Ov002_CountMonsters(1 - effect->player) < 2;
}
