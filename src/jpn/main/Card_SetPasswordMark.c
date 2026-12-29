#include "../game/card_properties.h"

void Card_SetPasswordMark(int card, int enabled) {
    Card_SetMark(card, 6, enabled);
}
