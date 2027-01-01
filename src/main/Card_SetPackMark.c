#include "game/card_data.h"

void Card_SetPackMark(int card, int enabled) {
    Card_SetMark(card, CARD_MARK_PACK, enabled);
}
