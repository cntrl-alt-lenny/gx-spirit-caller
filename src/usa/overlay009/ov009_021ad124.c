#include "../game/card_properties.h"
#include "../game/ov009_core.h"

/* Card_GetPasswordPrice  reads /bin/CARD_PwCost.bin */

int Ov009_GetCardPrice(Keypad *keypad, int card) {
    return Card_GetPasswordPrice(card);
}
