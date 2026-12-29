#include "../game/ov002_effects.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

/* Counts the face-up monsters of an attribute, leaving out one slot and those with flag bit 1 or 2
 * set. */
int Ov002_CountFaceUpMonstersOfAttributeExcept(int player, int attribute, int exceptSlot) {
    int i;
    int count;
    Ov002CardWord *card;
    char *row;

    row = ROW_BYTES(player);
    card = &CURSOR_SLOT(row).card;
    count = 0;

    for (i = 0; i < MONSTER_SLOTS;
            i++, card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot)),
            row += sizeof(Ov002Slot)) {
        if (i == exceptSlot) {
            continue;
        }
        if (card->id != 0 && CURSOR_SLOT(row).faceUp != 0) {
            u32 flags = CURSOR_SLOT(row).flags;
            if (!(((flags >> 1) | (flags >> 2)) & 1)) {
                if (Ov002_SlotHasAttribute(player, i, attribute) != 0) {
                    count++;
                }
            }
        }
    }

    return count;
}
