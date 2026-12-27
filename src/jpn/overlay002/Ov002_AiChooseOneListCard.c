#include "../game/ov002_ai.h"
#include "../game/ov002_list.h"

extern int Ov002_ListCards(int player, int card, int filter);
extern int Ov002_AiPickListIndex(int player, int effectId, int filter);
extern void Ov002_SetChosenListIndex(int index);
extern void Ov002_SetListSelectionOrder(int index, int order);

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
