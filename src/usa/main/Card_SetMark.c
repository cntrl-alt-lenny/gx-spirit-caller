#include "../game/save.h"
#include "../game/card_data.h"

void Card_SetMark(int id, int bit, int enabled) {
    int index = Card_GetIndex(id);
    unsigned int mask = 1U << bit;

    if (enabled) {
        gSave.cardMarks[index] |= mask;
    } else {
        gSave.cardMarks[index] &= ~mask;
    }
}
