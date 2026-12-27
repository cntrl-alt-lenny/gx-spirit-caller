#include "../game/card_data.h"

/* Two labels in the same table, at the card number and at its limit. */
typedef struct {
    u16 value;
    u16 pad2;
} LimitColumn;
extern LimitColumn data_020be72c[98], data_020be72e[98];

int Card_GetDeckLimit(int id) {
    u32 i;

    for (i = 0; i < 98; i++) {
        if (id == data_020be72c[i].value) {
            return data_020be72e[i].value;
        }
    }
    return 3;
}
