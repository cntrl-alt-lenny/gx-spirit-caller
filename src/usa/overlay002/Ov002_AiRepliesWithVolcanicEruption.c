#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_prediction.h"

int Ov002_AiRepliesWithVolcanicEruption(Ov002Effect *effect) {
    if (Ov002_AiCompareBoards(effect->player) >= 0) {
        return 0;
    }
    int monsters = Ov002_AiCountPriorityMonsterTargets(effect, 1 - effect->player, 1);
    int backRow = Ov002_AiCountPrioritySpellsAndTraps(1 - effect->player);

    return (monsters + backRow) != 0;
}
