#include "game/ov002_areas.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

int Ov002_CountSlotMatches(int player, int cardId) {
    int slot;
    int count = 0;
    for (slot = 0; slot <= FIELD_SLOT; slot++) {
        if (Ov002_SlotMatchesCardName(player, slot, cardId)) {
            count++;
        }
    }
    return count;
}
