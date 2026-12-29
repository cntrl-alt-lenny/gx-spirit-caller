#include "game/types.h"
#include "../game/ov002_request.h"

enum { MONSTERS_ONLY = 0x1, TRAPS_ONLY = 0x4, SPELLS_ONLY = 0x8, AS_COST = 0x10 };

void Ov002_RequestDiscardCostByCategory(int player, int count, int category) {
    u16 flags = 0;
    if (category == 1) {
        flags |= MONSTERS_ONLY;
    }
    if (category == 8) {
        flags |= TRAPS_ONLY;
    }
    if (category == 7) {
        flags |= SPELLS_ONLY;
    }
    flags |= AS_COST;
    Ov002_StartPlayerRequest(player, 2, count, flags);
}
