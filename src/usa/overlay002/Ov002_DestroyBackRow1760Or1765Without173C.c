#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"

int Ov002_DestroyBackRow1760Or1765Without173C(void) {
    int player, slot, pass;

    for (pass = 0; pass < 2; pass++) {
        Ov002Slot *card;
        char *cursor, *base;
        player = TURN.turnPlayer ^ pass;
        base = ROW_BYTES(player);
        card = (Ov002Slot *)(base + 0x94);
        cursor = base + SLOT_OFFSET(FIRST_BACK_ROW);
        for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT;
                slot++, card++, cursor += sizeof(Ov002Slot)) {
            if (card->card.id == 0x1760 || card->card.id == 0x1765) {
                u32 flags = CURSOR_SLOT(cursor).flags;
                u16 active = CURSOR_SLOT(cursor).faceUp;
                if ((active & ~((flags >> 6) & 1) & ~(((flags >> 1) | (flags >> 2)) & 1)) != 0) {
                    if (Ov002_CountActiveMonstersOfIncludingBattle(player, 0x173c) == 0) {
                        Ov002_DestroySlotBySourceId(player, slot, 0, 0);
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
