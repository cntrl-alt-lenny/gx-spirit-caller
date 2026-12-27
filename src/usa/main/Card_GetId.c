#include "../game/card_data.h"

u32 Card_GetId(int index) {
    return gCardData.cards->cards[index].id;
}
