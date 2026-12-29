#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_prediction.h"
#include "../game/ov002_slot_stats.h"

int Ov002_AiScoreAttackAgainst2000(int player, int slotIndex) {
    if (player == TURN.turnPlayer) {
        return 2000 - Ov002_GetSlotAttack(player, slotIndex);
    }
    return Ov002_GetSlotAttack(player, slotIndex) - 2000;
}
