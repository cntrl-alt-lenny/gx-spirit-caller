#include "game/card_data.h"

int Card_HasDuelUseMark(int card) {
    return Card_HasMark(card, CARD_MARK_DUEL_USE);
}
