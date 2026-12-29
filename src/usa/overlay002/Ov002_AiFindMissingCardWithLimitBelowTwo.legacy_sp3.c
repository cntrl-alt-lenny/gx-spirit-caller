#include "../game/ov002_ai.h"
#include "../game/ov002_list.h"
#include "../game/ov002_ai_targets.h"

extern int Card_GetDeckLimit(int id);

int Ov002_AiFindMissingCardWithLimitBelowTwo(int player) {
    Ov002CardWord *entry;
    unsigned int i;
    unsigned int id;

    i = 0;
    if (i < CARD_LIST.count) {
        entry = LIST_CARDS;
        do {
            if (Ov002_AiIsListCardSelected(i) == 0) {
                id = entry->id;
                if (Ov002_AiHasCardInHandOrField(player, id) == 0) {
                    if (Card_GetDeckLimit(id) <= 1) {
                        return i;
                    }
                }
            }
            i++;
            entry++;
        } while (i < CARD_LIST.count);
    }
    return -1;
}
