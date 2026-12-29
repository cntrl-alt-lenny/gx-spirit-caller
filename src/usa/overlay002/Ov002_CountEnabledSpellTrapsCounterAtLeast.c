#include "../game/ov002_effects.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_slot_stats.h"

/* Count the active copies of a card in the back row and Field Spell zone by their slot counter. */
int Ov002_CountEnabledSpellTrapsCounterAtLeast(int player, int id, int minimum) {
    int slot;
    int count = 0;
    char *cursor = ROW_BYTES(player) + FIRST_BACK_ROW * sizeof(Ov002Slot);

    for (slot = FIRST_BACK_ROW; slot <= FIELD_SLOT; slot++, cursor += sizeof(Ov002Slot)) {
        int slotId = Ov002_GetSlotCardId(player, slot);
        u32 flags;
        u32 faceUp;

        if (slotId <= 0) {
            continue;
        }
        if (slotId != id) {
            continue;
        }
        flags = CURSOR_SLOT(cursor).flags;
        faceUp = CURSOR_SLOT(cursor).faceUp;
        if (EFFECT_ACTIVE(faceUp, flags) == 0) {
            continue;
        }
        if (CURSOR_SLOT(cursor).counter >= (u32)minimum) {
            count++;
        }
    }
    return count;
}
