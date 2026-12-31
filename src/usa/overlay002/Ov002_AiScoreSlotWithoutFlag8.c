#include "../game/ov002_ai.h"
#include "../game/ov002_field.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiScoreSlotWithoutFlag8(int player, int slotIndex) {
    if ((SLOT(player, slotIndex).flags >> 8) & 1) {
        return 0;
    }
    return (slotIndex <= 4 ? 1 : 0) + 1;
}
