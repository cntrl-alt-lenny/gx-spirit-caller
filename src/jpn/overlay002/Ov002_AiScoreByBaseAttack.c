#include "../game/ov002_ai.h"
#include "../game/ov002_prediction.h"
#include "../game/ov002_slot_stats.h"

int Ov002_AiScoreByBaseAttack(int player, int slotIndex) {
    return Ov002_GetSlotBaseAttack(player, slotIndex);
}
