#include "game/card_tests.h"
#include "game/card_data.h"
#include "game/card_kinds.h"

int Card_IsRitualMonster(int id) {
    return Card_GetFrame(id) == FRAME_RITUAL;
}
