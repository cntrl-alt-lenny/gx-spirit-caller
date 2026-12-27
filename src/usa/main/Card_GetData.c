#include "../game/card_data.h"

CardRecord *Card_GetData(int id) {
    return &gCardData.cards->cards[Card_GetIndex(id)];
}
