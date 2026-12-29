#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId) {
    unsigned short head = CHAIN(PLAYER_OFFSET(player), slot);

    return Ov002_CountMatchingLinks(player, head, sourceId, 1, 0, 0);
}
