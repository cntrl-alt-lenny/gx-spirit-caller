#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

extern int Card_IsSpirit(int id);

/* Tries the End Phase effect of the first active Spirit monster with flag 16, 17 or 19 set, the
 * turn player's side first, and returns 0 whether or not it triggers. Returns 1 when there is none
 * or Spiritual Energy Settle Machine is active. */
int Ov002_EndPhaseSpiritMonsters(int turnPlayer) {
    int side;

    if (Ov002_CountActiveCards(SPIRITUAL_ENERGY_SETTLE_MACHINE)) {
        return 1;
    }
    for (side = 0; side < 2; side++) {
        int player = turnPlayer ^ side;
        int slot;
        int id;
        char *row = ROW_BYTES(player);

        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++, row += sizeof(Ov002Slot)) {
            id = Ov002_GetSlotCardId(player, slot);
            if (Card_IsSpirit(id)) {
                u32 flags = CURSOR_SLOT(row).flags;

                if (((flags >> 16) & 1) || ((flags >> 17) & 1) || ((flags >> 19) & 1)) {
                    u32 faceUp = CURSOR_SLOT(row).faceUp;

                    if (EFFECT_ACTIVE(faceUp, flags)) {
                        u32 trigger = CARD_TRIGGER(TRIGGER_BITS(EVENT_END_PHASE), player, slot, id);

                        Ov002_TryTriggerEffect(trigger, (u16)COPY(SLOT(player, slot).card), 0);
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
