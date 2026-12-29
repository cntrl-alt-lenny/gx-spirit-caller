#include "../game/card_properties.h"

void Card_SetDuelUseMark(int card, int enabled) {
    Card_SetMark(card, 2, enabled);
}
