#include "game/card_data.h"

void Card_SetOldGameTradeMark(int card, int enabled) {
    Card_SetMark(card, CARD_MARK_OLD_GAME_TRADE, enabled);
}
