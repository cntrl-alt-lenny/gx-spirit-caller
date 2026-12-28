#include "../game/ov002_ai.h"
#include "../game/ov002_list.h"

extern int Ov002_AiIsListCardSelected(int index);
extern int Ov002_AiHasCardInHandOrField(int player, int cardId);
extern int Ov002_AiIsPriorityCard(int id, int excludeConditional);
extern int Card_GetDeckLimit(int id);

int Ov002_AiFindMissingPriorityOrLimitedCard(int player) {
    unsigned listIndex;

    for (listIndex = 0; listIndex < CARD_LIST.count; listIndex++) {
        int id;
        if (Ov002_AiIsListCardSelected(listIndex) != 0) {
            continue;
        }
        id = LIST_CARDS[listIndex].id;
        if (Ov002_AiHasCardInHandOrField(player, id) != 0) {
            continue;
        }
        if (Ov002_AiIsPriorityCard(id, 0) != 0) {
            return listIndex;
        }
        if (Card_GetDeckLimit(id) < 3) {
            return listIndex;
        }
    }
    return -1;
}
