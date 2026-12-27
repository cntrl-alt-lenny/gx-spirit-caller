#include "../game/card_data.h"

extern u8 data_02105ae0[];          /* gSave.cardCounts */

u8 Card_GetOwnedCount(int id) {
    int index = Card_GetIndex(id);

    if (index % 2 == 0) {
        return data_02105ae0[index / 2] & 0xf;
    }
    return (data_02105ae0[index / 2] & 0xf0) >> 4;
}
