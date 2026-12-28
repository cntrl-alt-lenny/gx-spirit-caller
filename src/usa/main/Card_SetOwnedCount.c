#include "../game/card_data.h"

extern u8 gSave_OwnedCardCounts[];          /* gSave.cardCounts */

void Card_SetOwnedCount(int id, int count) {
    int index = Card_GetIndex(id);

    if (index % 2 == 0) {
        gSave_OwnedCardCounts[index / 2] &= 0xf0;
        gSave_OwnedCardCounts[index / 2] |= count;
    } else {
        gSave_OwnedCardCounts[index / 2] = (gSave_OwnedCardCounts[index / 2] & 0xf) | (count << 4);
    }
}
