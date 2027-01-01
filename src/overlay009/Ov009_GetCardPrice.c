#include "game/card_properties.h"
#include "game/ov009_core.h"

/* The price in points, from /bin/CARD_PwCost.bin, before the discount of the spirit. */
int Ov009_GetCardPrice(Keypad *keypad, int card) {
    return Card_GetPasswordPrice(card);
}
