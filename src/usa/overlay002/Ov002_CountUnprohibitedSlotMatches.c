#include "game/ov002_areas.h"

extern int Ov002_SlotMatchesCardId(int player, int slot, int cardId);
extern int Ov002_IsSlotProhibited(int player, int slot);

int Ov002_CountUnprohibitedSlotMatches(int player, int cardId) {
    int slot;
    int count = 0;

    for (slot = 0; slot <= FIELD_SLOT; slot++) {
        if (Ov002_SlotMatchesCardId(player, slot, cardId) != 0) {
            if (Ov002_IsSlotProhibited(player, slot) == 0) {
                count++;
            }
        }
    }
    return count;
}
