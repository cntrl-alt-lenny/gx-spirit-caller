#include "../game/ov002_field.h"
#include "../game/ov002_slot_stats.h"

/* Returns the slot holding the copy, player in the low byte and slot in the high, or -1. */
int Ov002_FindSlotByCopy(int copy) {
    int player;

    for (player = 0; player < 2; player++) {
        Ov002Slot *slots = DUEL.players[player & 1].slots;
        int slot;
        for (slot = 0; slot <= FIELD_SLOT; slot++) {
            if (slots[slot].card.id == 0) {
                continue;
            }
            if (COPY(slots[slot].card) == copy) {
                return (u16)((u8)player | ((u8)slot << 8));
            }
        }
    }
    return -1;
}
