#include "../game/card_data.h"

void Card_SetNew(int id, int enabled) {
    Card_SetMark(id, CARD_MARK_NEW, enabled);
}
