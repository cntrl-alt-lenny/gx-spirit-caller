#include "../game/card_data.h"

int Card_IsNew(int id) {
    return Card_HasMark(id, CARD_MARK_NEW);
}
