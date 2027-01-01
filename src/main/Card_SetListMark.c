#include "game/card_data.h"

void Card_SetListMark(int card, int enabled) {
    Card_SetMark(card, CARD_MARK_LIST, enabled);
}
