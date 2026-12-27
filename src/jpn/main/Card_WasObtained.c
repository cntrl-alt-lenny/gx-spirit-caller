#include "../game/card_data.h"

int Card_WasObtained(int id) {
    return Card_HasMark(id, CARD_MARK_OBTAINED);
}
