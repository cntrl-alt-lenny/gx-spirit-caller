#include "../game/ov002_ai.h"
#include "../game/ov002_core.h"
#include "../game/ov002_prediction.h"

int Ov002_AiScoreDefenseMinusAttack(int player, int slotIndex) {
    int stats[AI_STAT_WORDS];

    Ov002_ComputeCardStats(player, slotIndex, (Ov002CardStats *)stats);
    return stats[AI_STAT_DEFENCE] - stats[AI_STAT_ATTACK];
}
