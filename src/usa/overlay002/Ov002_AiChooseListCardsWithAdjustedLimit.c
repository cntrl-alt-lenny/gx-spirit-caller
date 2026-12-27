#include "../game/ov002_ai.h"
#include "../game/ov002_list.h"

extern int Ov002_ListCards(int player, int card, int filter);
extern int Ov002_CountSpellsAndTraps(int player);
extern int Ov002_AiPickListIndex(int player, int effectId, int filter);
extern void Ov002_SetChosenListIndex(int index);
extern void Ov002_SetListSelectionOrder(int index, int order);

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
