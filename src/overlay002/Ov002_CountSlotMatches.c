#include "game/ov002_areas.h"

extern int Ov002_SlotMatchesCardId(int player, int slot, int cardId);

int Ov002_CountSlotMatches(int player, int cardId) {
    int slot;
    int count = 0;
    for (slot = 0; slot <= FIELD_SLOT; slot++) {
        if (Ov002_SlotMatchesCardId(player, slot, cardId)) {
            count++;
        }
    }
    return count;
}
