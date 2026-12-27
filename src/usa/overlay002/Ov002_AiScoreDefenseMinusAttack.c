#include "../game/ov002_ai.h"

extern void Ov002_ComputeCardStats(int player, int slot, int *ctx);

int Ov002_AiScoreDefenseMinusAttack(int player, int slotIndex) {
    int stats[AI_STAT_WORDS];

    Ov002_ComputeCardStats(player, slotIndex, stats);
    return stats[AI_STAT_DEFENCE] - stats[AI_STAT_ATTACK];
}
