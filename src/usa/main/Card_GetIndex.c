#include "../game/card_data.h"

u16 Card_GetIndex(int id) {
    if (id < CARD_FIRST_ID) {
        return 0;
    }
    return gCardData.cards->indices[id - CARD_FIRST_ID];
}
