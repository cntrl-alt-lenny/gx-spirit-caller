#include "../game/ov002_list.h"
#include "../game/ov002_card_tables.h"
#include "../game/ov002_list_actions.h"

int Ov002_ListCards(int player, int card, int filter) {
    int handler = Ov002_FindCardListHandlerIndex((u16)card);

    CARD_LIST.count = 0;
    if (handler >= 0) {
        gOv002_CardListHandlers[handler].function(player, card, filter);
    }
    return CARD_LIST.count;
}
