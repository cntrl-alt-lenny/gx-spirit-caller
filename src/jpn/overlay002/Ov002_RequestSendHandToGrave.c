#include "game/types.h"
#include "../game/ov002_request.h"

enum { MONSTERS_ONLY = 0x1, SPELLS_ONLY = 0x8, SEND_TO_GRAVE = 0x20 };

void Ov002_RequestSendHandToGrave(int player, int count, int monstersOnly, int spellsOnly) {
    u16 flags = 0;
    if (monstersOnly != 0) {
        flags |= MONSTERS_ONLY;
    }
    if (spellsOnly != 0) {
        flags |= SPELLS_ONLY;
    }
    flags |= SEND_TO_GRAVE;
    Ov002_StartPlayerRequest(player, 2, (u16)count, flags);
}
