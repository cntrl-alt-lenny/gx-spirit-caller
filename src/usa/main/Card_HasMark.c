#include "../game/card_data.h"

extern u8 data_02105dd8[];          /* gSave.cardMarks */

int Card_HasMark(int id, int bit) {
    return (data_02105dd8[Card_GetIndex(id)] & (1 << bit)) ? 1 : 0;
}
