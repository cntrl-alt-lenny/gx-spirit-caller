#include "../game/card_data.h"

extern u8 gSave_OwnedCardCounts[];          /* gSave.cardCounts */

u8 Card_GetOwnedCount(int id) {
    int index = Card_GetIndex(id);

    if (index % 2 == 0) {
        return gSave_OwnedCardCounts[index / 2] & 0xf;
    }
    return (gSave_OwnedCardCounts[index / 2] & 0xf0) >> 4;
}
