#include "../game/card_data.h"

extern u8 gSave_CardMarks[];          /* gSave.cardMarks */

int Card_HasMark(int id, int bit) {
    return (gSave_CardMarks[Card_GetIndex(id)] & (1 << bit)) ? 1 : 0;
}
