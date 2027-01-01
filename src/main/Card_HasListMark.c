#include "game/card_data.h"

int Card_HasListMark(int card) {
    return Card_HasMark(card, CARD_MARK_LIST);
}
