#include "game/types.h"
#include "../game/ov002_request.h"

enum { MONSTERS_ONLY = 0x1, SPELLS_ONLY = 0x8, AS_COST = 0x10, SEND_TO_GRAVE = 0x20 };

void Ov002_RequestSendHandAsCost(int player, int count, int monstersOnly, int spellsOnly) {
    u16 flags = 0;
    if (monstersOnly) {
        flags |= MONSTERS_ONLY;
    }
    if (spellsOnly) {
        flags |= SPELLS_ONLY;
    }
    flags |= AS_COST | SEND_TO_GRAVE;
    Ov002_StartPlayerRequest(player, 2, (u16)count, flags);
}
