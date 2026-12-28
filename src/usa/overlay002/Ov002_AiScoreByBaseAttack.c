#include "../game/ov002_ai.h"

extern int Ov002_GetSlotBaseAttack(int player, int slot);

int Ov002_AiScoreByBaseAttack(int player, int slotIndex) {
    return Ov002_GetSlotBaseAttack(player, slotIndex);
}
