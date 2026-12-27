#include "../game/card_data.h"

extern u8 data_02105ae0[];          /* gSave.cardCounts */

void Card_SetOwnedCount(int id, int count) {
    int index = Card_GetIndex(id);

    if (index % 2 == 0) {
        data_02105ae0[index / 2] &= 0xf0;
        data_02105ae0[index / 2] |= count;
    } else {
        data_02105ae0[index / 2] = (data_02105ae0[index / 2] & 0xf) | (count << 4);
    }
}
