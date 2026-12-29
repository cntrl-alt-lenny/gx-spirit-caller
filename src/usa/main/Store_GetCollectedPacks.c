/* Return one bit per pack for which the player has at least 80 percent of the cards. */

#include "../game/deck.h"
#include "../game/shop_stock.h"

int Store_GetCollectedPacks(void) {
    int i;
    unsigned int mask = 0;

    for (i = 0; i < 26; i++) {
        if ((int)Pack_GetPercent(i + 1) >= 80) {
            mask |= 1u << i;
        }
    }
    return mask;
}
