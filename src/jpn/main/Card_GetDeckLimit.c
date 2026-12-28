#include "../game/card_data.h"

/* Two labels in the same table, at the card number and at its limit. */
enum { LIMIT_COUNT = 98 };

typedef struct {
    u16 value;
    u16 pad2;
} LimitColumn;
extern LimitColumn gCardDeckLimits[LIMIT_COUNT], gCardDeckLimits_Limit[LIMIT_COUNT];

int Card_GetDeckLimit(int id) {
    u32 i;

    for (i = 0; i < LIMIT_COUNT; i++) {
        if (id == gCardDeckLimits[i].value) {
            return gCardDeckLimits_Limit[i].value;
        }
    }
    return 3;
}
