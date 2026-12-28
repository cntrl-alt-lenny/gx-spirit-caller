#include "../game/card_data.h"

/* Two labels in the same table, at the card number and at its limit. */
typedef struct {
    u16 value;
    u16 pad2;
} LimitColumn;
extern LimitColumn gCardDeckLimits[98], gCardDeckLimits_Limit[98];

int Card_GetDeckLimit(int id) {
    u32 i;

    for (i = 0; i < 98; i++) {
        if (id == gCardDeckLimits[i].value) {
            return gCardDeckLimits_Limit[i].value;
        }
    }
    return 3;
}
