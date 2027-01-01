#include "game/card_data.h"

int Card_HasPackMark(int card) {
    return Card_HasMark(card, CARD_MARK_PACK);
}
