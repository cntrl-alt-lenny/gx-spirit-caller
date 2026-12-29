#include "../game/ov002_ai.h"
#include "../game/ov002_core.h"
#include "../game/ov002_prediction.h"

int Ov002_AiSumMonsterAttack(int viewer, int player) {
    int stats[AI_STAT_WORDS];
    int slot;
    int sum = 0;

    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
        if (viewer == player) {
            Ov002_ComputeFaceUpCardStats(player, slot, stats);
        } else {
            Ov002_AiEstimateCardStats(player, slot, stats);
        }
        sum += stats[AI_STAT_ATTACK];
    }
    return sum;
}
