#include "../game/card_data.h"

extern u8 data_02105dd8[];          /* gSave.cardMarks */

void Card_SetMark(int id, int bit, int enabled) {
    int index = Card_GetIndex(id);
    unsigned int mask = 1U << bit;

    if (enabled) {
        data_02105dd8[index] |= mask;
    } else {
        data_02105dd8[index] &= ~mask;
    }
}
