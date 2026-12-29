#include "../game/ov002_effect.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"

int Ov002_TriggerCardOfSafeReturn(void) {
    int changed = 0;
    int player, pass, slot;
    int id, copy;
    Ov002CardWord *card;
    char *cursor;

    Ov002EventDetail param;
    for (pass = 0; pass < 2; pass++) {
        player = TURN.turnPlayer ^ pass;
        card = &SLOT(player, FIRST_BACK_ROW).card;
        cursor = ROW_BYTES(player) + SLOT_OFFSET(FIRST_BACK_ROW);
        for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
            id = card->id;
            copy = CURSOR_SLOT(cursor).counter;
            if (id == CARD_OF_SAFE_RETURN && copy != 0) {
                u32 flags;
                Ov002_QueueSetSlotCounter(player, slot, 0);
                flags = CURSOR_SLOT(cursor).flags;
                if (EFFECT_ACTIVE(CURSOR_SLOT(cursor).faceUp, flags)) {
                    param.player = player;
                    param.copy = copy;
                    Ov002_TryTriggerEffect(
                            ((player << 31) & 0x80000000) | 0x200000 | 0x10000000 |
                                    ((u32)((unsigned long long)slot << 16) & 0x1f0000) | (u16)id,
                            (u16)(COPY_AT(card)), param.raw);
                    changed = 1;
                }
            }
            card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot));
            cursor += sizeof(Ov002Slot);
        }
    }
    return changed;
}
