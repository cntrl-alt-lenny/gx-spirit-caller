#include "../game/save.h"
#include "../game/card_data.h"

void Card_SetOwnedCount(int id, int count) {
    int index = Card_GetIndex(id);

    if (index % 2 == 0) {
        gSave.cardCounts[index / 2] &= 0xf0;
        gSave.cardCounts[index / 2] |= count;
    } else {
        gSave.cardCounts[index / 2] = (gSave.cardCounts[index / 2] & 0xf) | (count << 4);
    }
}
