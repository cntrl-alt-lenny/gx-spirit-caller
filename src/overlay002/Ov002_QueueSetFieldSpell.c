#include "game/card_ids.h"
#include "game/ov002_chain.h"
#include "game/ov002_leave_field.h"
#include "game/ov002_queue.h"
#include "game/ov002_slot_stats.h"

extern int Card_HasSameName(int first, int second);

/* Sets the field spell. If that replaces Umi, it asks to destroy the face-up Tornado Walls whose
 * flag bit 6 (effect off) is clear. */
void Ov002_QueueSetFieldSpell(int cardId) {
    int player, slot, i;

    Ov002_QueueCommand(DUEL_CMD_SET_FIELD_SPELL, cardId, 1, 0);
    if (Ov002_IsCurrentFieldSpell(UMI) == 0) {
        return;
    }
    if (Card_HasSameName(cardId, UMI) != 0) {
        return;
    }
    for (i = 0; i < 2; i++) {
        player = DUEL.turnPlayer ^ i;
        for (slot = FIRST_BACK_ROW; slot <= FIELD_SLOT; slot++) {
            if (SLOT(player, slot).card.id == TORNADO_WALL && SLOT(player, slot).active != 0 &&
                    !((SLOT(player, slot).flags >> SLOT_EFFECTS_DISABLED_BIT) & 1)) {
                Ov002_DestroySlotBySourceId(player, slot, 0, 0);
            }
        }
    }
}
