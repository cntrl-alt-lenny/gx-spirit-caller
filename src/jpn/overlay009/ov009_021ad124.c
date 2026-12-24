#include "../game/ov009_core.h"

extern int Card_GetPasswordPrice(int card);         /* reads /bin/CARD_PwCost.bin */

int Ov009_GetCardPrice(Keypad *keypad, int card) {
    return Card_GetPasswordPrice(card);
}
