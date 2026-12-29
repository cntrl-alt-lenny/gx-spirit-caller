#include "../game/ov002_list.h"
#include "../game/ov002_card_tables.h"
#include "../game/ov002_list_actions.h"

/* Run the same list builder, then restore the count. The appended entries remain. */
int Ov002_CountListableCards(int player, int card, int filter) {
    int handler;
    int before;
    int after;

    handler = Ov002_FindCardListHandlerIndex((u16)card);
    before = CARD_LIST.count;
    if (handler >= 0) {
        gOv002_CardListHandlers[handler].function(player, card, filter);
    }
    after = CARD_LIST.count;
    CARD_LIST.count = before;
    return after - before;
}
