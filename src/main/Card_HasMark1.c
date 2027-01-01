#include "game/card_properties.h"

int Card_HasMark1(int card) {
    return Card_HasMark(card, CARD_MARK_PICTURE_LOADED);
}
