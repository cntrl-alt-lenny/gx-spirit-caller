#include "../game/ov002_ai.h"
#include "../game/ov002_list.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_list_actions.h"

int Ov002_AiChooseListCards(int player, int effectId, int filter, int limit) {
    int result = Ov002_ListCards(player, effectId, filter);

    if (limit >= result) {
        limit = result;
    }
    AI_STATE.player = player;
    int chosen;
    for (chosen = 0; chosen < limit; chosen++) {
        int index = Ov002_AiPickListIndex(player, effectId, filter);
        if (index < 0) {
            break;
        }
        Ov002_SetChosenListIndex(index);
        Ov002_SetListSelectionOrder(index, chosen + 1);
    }
    TURN.dialogResult = chosen;
    return chosen;
}
