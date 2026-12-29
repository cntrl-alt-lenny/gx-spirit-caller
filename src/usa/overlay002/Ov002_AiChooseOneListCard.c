#include "../game/ov002_ai.h"
#include "../game/ov002_list.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_list_actions.h"

int Ov002_AiChooseOneListCard(int player, int effectId, int filter) {
    int index;

    if (Ov002_ListCards(player, effectId, filter) == 0) {
        return -1;
    }
    AI_STATE.player = player;
    index = Ov002_AiPickListIndex(player, effectId, filter);
    if (index < 0) {
        return -1;
    }
    Ov002_SetChosenListIndex(index);
    Ov002_SetListSelectionOrder(index, 1);
    TURN.dialogResult = 1;
    return index;
}
