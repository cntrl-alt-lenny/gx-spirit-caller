#include "game/card_data.h"

/* Two labels in the same table, at the card number and at its limit. */
typedef struct {
    u16 value;
    u16 pad2;
} LimitColumn;
extern LimitColumn data_020be820[98], data_020be822[98];

int Card_GetDeckLimit(int id) {
    u32 i;

    for (i = 0; i < 98; i++) {
        if (id == data_020be820[i].value) {
            return data_020be822[i].value;
        }
    }
    return 3;
}
