#include "../game/save.h"
#include "../game/card_data.h"

u8 Card_GetOwnedCount(int id) {
    int index = Card_GetIndex(id);

    if (index % 2 == 0) {
        return gSave.cardCounts[index / 2] & 0xf;
    }
    return (gSave.cardCounts[index / 2] & 0xf0) >> 4;
}
