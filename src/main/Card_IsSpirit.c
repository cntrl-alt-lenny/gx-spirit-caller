#include "game/card_tests.h"
#include "game/card_data.h"
#include "game/card_kinds.h"

int Card_IsSpirit(int id) {
    return Card_GetKind(id) == CARD_KIND_SPIRIT;
}
