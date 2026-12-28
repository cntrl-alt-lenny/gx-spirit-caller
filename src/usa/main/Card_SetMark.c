#include "../game/card_data.h"

extern u8 gSave_CardMarks[];          /* gSave.cardMarks */

void Card_SetMark(int id, int bit, int enabled) {
    int index = Card_GetIndex(id);
    unsigned int mask = 1U << bit;

    if (enabled) {
        gSave_CardMarks[index] |= mask;
    } else {
        gSave_CardMarks[index] &= ~mask;
    }
}
