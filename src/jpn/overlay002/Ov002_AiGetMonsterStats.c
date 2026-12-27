#include "../game/ov002_ai.h"

extern void Ov002_ComputeFaceUpCardStats(int player, int slot, int *stats);
extern void Ov002_AiEstimateCardStats(int player, int slot, int *stats);

void Ov002_AiGetMonsterStats(int player, int slot, int *stats) {
    if (AI_STATE.player == player) {
        Ov002_ComputeFaceUpCardStats(player, slot, stats);
    } else {
        Ov002_AiEstimateCardStats(player, slot, stats);
    }
}
