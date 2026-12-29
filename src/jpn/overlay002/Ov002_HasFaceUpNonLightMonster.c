#include "../game/ov002_effects.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

s32 Ov002_HasFaceUpNonLightMonster(s32 player) {
    s32 slot;
    Ov002CardWord *card;
    char *cursor = ROW_BYTES(player);

    card = &CURSOR_SLOT(cursor).card;
    for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
        if (card->id != 0 && CURSOR_SLOT(cursor).faceUp != 0) {
            u32 flags = CURSOR_SLOT(cursor).flags;
            if ((((flags >> 1) | (flags >> 2)) & 1) == 0) {
                if (Ov002_SlotHasAttribute(player, slot, ATTR_LIGHT) == 0) {
                    return 1;
                }
            }
        }
        card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot));
        cursor += sizeof(Ov002Slot);
    }
    return 0;
}
