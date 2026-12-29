#include "../game/card_properties.h"
#include "../game/card_data.h"

int Card_GetDeckLimit(int id) {
    u32 i;

    for (i = 0; i < CARD_LIMIT_COUNT; i++) {
        if (id == gCardDeckLimits[i].cardId) {
            return gCardDeckLimits[i].limit;
        }
    }
    return 3;
}
