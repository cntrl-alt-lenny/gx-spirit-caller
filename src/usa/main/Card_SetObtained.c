#include "../game/card_data.h"

void Card_SetObtained(int id, int enabled) {
    Card_SetMark(id, CARD_MARK_OBTAINED, enabled);
}
