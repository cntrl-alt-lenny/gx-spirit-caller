#include "game/card_properties.h"

void Card_SetDuelUseMark(int card, int enabled) {
    Card_SetMark(card, CARD_MARK_DUEL_USE, enabled);
}
