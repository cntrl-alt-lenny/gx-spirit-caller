#include "../game/ov002_effects.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

/* Pass -1 as exceptSlot to count every monster slot. */
int Ov002_CountFaceUpMonstersOfTypeExcept(int player, int type, int exceptSlot) {
    int slot;
    int count;
    Ov002Slot *card;
    char *row = ROW_BYTES(player);

    count = 0;
    /* The original keeps two cursors: one for the id, one for the rest of the slot. */
    card = &CURSOR_SLOT(row);
    for (slot = 0; slot < MONSTER_SLOTS; slot++, card++, row += sizeof(Ov002Slot)) {
        if (slot == exceptSlot) {
            continue;
        }
        if (card->card.id != 0 && CURSOR_SLOT(row).faceUp != 0) {
            u32 flags = CURSOR_SLOT(row).flags;

            if (!(((flags >> 1) | (flags >> 2)) & 1)) {
                if (type == Ov002_GetSlotType(player, slot)) {
                    count++;
                }
            }
        }
    }
    return count;
}
