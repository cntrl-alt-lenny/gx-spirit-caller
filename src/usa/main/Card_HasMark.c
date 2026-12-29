#include "../game/save.h"
#include "../game/card_data.h"

int Card_HasMark(int id, int bit) {
    return (gSave.cardMarks[Card_GetIndex(id)] & (1 << bit)) ? 1 : 0;
}
