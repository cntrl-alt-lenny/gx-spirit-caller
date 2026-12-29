#include "../game/card_properties.h"
#include "../game/card_data.h"

u16 Card_GetSortOrder(int id) {
    return gCardData.cards->sortOrder[Card_GetIndex(id)];
}
