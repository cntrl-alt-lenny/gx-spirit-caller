#include "../game/ov002_ai.h"
#include "../game/ov002_core.h"
#include "../game/ov002_prediction.h"

void Ov002_AiGetMonsterStats(int player, int slot, int *stats) {
    if (AI_STATE.player == player) {
        Ov002_ComputeFaceUpCardStats(player, slot, stats);
    } else {
        Ov002_AiEstimateCardStats(player, slot, stats);
    }
}
