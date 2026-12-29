#include "../game/ov002_ai.h"
#include "../game/ov002_list.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_list_actions.h"

int Ov002_AiChooseListCardsWithAdjustedLimit(int player, int effectId, int filter, int requested) {
    int limit = requested;
    int available = Ov002_ListCards(player, effectId, filter);
    int chosen;

    if (limit >= available) {
        limit = available;
    }
    AI_STATE.player = player;
    if (effectId == 0x18e0) {
        int backRowCount = Ov002_CountSpellsAndTraps(1 - player);
        if (limit >= backRowCount) {
            limit = backRowCount;
        }
    }
    if (limit == 0) {
        limit = 1;
    }
    chosen = 0;
    if (limit > 0) {
        do {
            int result = Ov002_AiPickListIndex(player, effectId, filter);
            if (result < 0) {
                break;
            }
            Ov002_SetChosenListIndex(result);
            Ov002_SetListSelectionOrder(result, chosen + 1);
            chosen++;
        } while (chosen < limit);
    }
    TURN.dialogResult = chosen;
    return chosen;
}
