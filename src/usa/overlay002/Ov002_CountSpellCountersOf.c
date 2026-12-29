#include "../game/ov002_field.h"
#include "../game/ov002_counters.h"

/* Each occupied face-up slot contributes its spell counter count. */
int Ov002_CountSpellCountersOf(int player) {
    int slot;
    int total = 0;

    for (slot = 0; slot <= FIELD_SLOT; slot++) {
        if (SLOT(player, slot).card.id != 0 && SLOT(player, slot).faceUp != 0) {
            total += Ov002_GetSlotSpellCounterCount(player, slot);
        }
    }
    return total;
}
