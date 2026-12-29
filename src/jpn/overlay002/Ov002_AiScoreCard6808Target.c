#include "../game/ov002_ai.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_stats.h"

int Ov002_AiScoreCard6808Target(int player, int slotIndex) {
    int level = Ov002_GetSlotLevel(player, slotIndex);

    if (Ov002_CountListableCards(player, 0x1a98, level)) {
        if (Ov002_AiIsPreviousOpposingLinkTarget(player, slotIndex)) {
            return 0x64;
        }
        return level;
    }
    return 0;
}
