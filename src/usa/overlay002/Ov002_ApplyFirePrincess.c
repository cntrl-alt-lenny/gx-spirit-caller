#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_stats.h"

int Ov002_ApplyFirePrincess(void) {
    int changed = 0;
    int slot, player, passOrHit, amount, other;
    Ov002CardWord *card;
    char *cursor;

    for (passOrHit = 0; passOrHit < 2; passOrHit++) {
        player = TURN.turnPlayer ^ passOrHit;
        cursor = ROW_BYTES(player);
        card = &CURSOR_SLOT(cursor).card;
        other = 1 - player;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            int id = Ov002_GetSlotCardId(player, slot);
            amount = CURSOR_SLOT(cursor).counter;
            if (id == FIRE_PRINCESS && amount != 0) {
                u32 flags;
                Ov002_QueueSetSlotCounter(player, slot, 0);
                flags = CURSOR_SLOT(cursor).flags;
                if (EFFECT_ACTIVE(CURSOR_SLOT(cursor).faceUp, flags)) {
                    Ov002_QueueCardActivation(player, slot, COPY_AT(card));
                    /* The original reuses the outer player loop counter here. */
                    for (passOrHit = 0; passOrHit < amount; passOrHit++) {
                        Ov002_QueueLoseLifePointsByEffect(other, 500, 1, FIRE_PRINCESS);
                    }
                    changed = 1;
                }
            }
            cursor += sizeof(Ov002Slot);
            card = (Ov002CardWord *)((char *)card + sizeof(Ov002Slot));
        }
    }
    return changed;
}
