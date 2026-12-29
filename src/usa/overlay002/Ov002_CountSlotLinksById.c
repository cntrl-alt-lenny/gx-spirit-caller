#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CountSlotLinksById(int player, int slot, int sourceId) {
    unsigned short head = CHAIN(PLAYER_OFFSET(player), slot);

    return Ov002_CountMatchingLinks(player, head, sourceId, 0, 0, 0);
}
