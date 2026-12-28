#include "../game/ov002_field.h"

/* The slot's counter, or 0 for a card without a counter limit. */
extern int Ov002_GetSlotSpellCounterCount(int player, int slot);

/* The total on the player's face-up cards. */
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
