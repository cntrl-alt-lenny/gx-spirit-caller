#include "../game/ov002_ai.h"

extern void Ov002_ComputeFaceUpCardStats(int player, int slot, int *stats);
extern void Ov002_AiEstimateCardStats(int player, int slot, int *stats);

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
