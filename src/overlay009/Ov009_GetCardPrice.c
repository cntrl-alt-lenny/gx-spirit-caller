#include "game/ov009_core.h"

extern int func_0202c028(int card);         /* reads /bin/CARD_PwCost.bin */

int Ov009_GetCardPrice(Keypad *keypad, int card) {
    return func_0202c028(card);
}
