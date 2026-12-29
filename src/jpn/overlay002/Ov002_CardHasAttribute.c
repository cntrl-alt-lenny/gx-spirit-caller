#include "../game/card_data.h"
#include "../game/ov002_slot_stats.h"

int Ov002_CardHasAttribute(int cardId, int attribute) {
    return Card_GetAttribute(cardId) == attribute;
}
