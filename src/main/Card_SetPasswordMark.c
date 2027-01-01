#include "game/card_properties.h"

void Card_SetPasswordMark(int card, int enabled) {
    Card_SetMark(card, CARD_MARK_PASSWORD, enabled);
}
