#include "../game/ov002_battle.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_stats.h"

extern int Card_GetSpellCounterLimit(int card);
extern void Ov002_QueueAddSlotEffect(int player, int slot, u16 effectKey, int kindAndParameter,
        u16 value);

/* Adds counters to the card in the slot, or takes them away if `change` is negative. Silent Magician
 * LV4 reaching five queues the slot marker that Ov002_CanActivateSilentMagicianLV4 looks for; the
 * fourth counter triggers Tower of Babel. */
void Ov002_QueueChangeCappedCounters(int player, int slot, int change) {
    int count = Ov002_GetSlotSpellCounterCount(player, slot);
    int limit = Card_GetSpellCounterLimit(Ov002_GetSlotCardId(player, slot));

    if (limit == 0) {
        return;
    }
    if (change > 0) {
        if ((SLOT(player, slot).flags >> 6) & 1) {
            return;
        }
        if (count < limit) {
            Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CHANGE_COUNTERS),
                    (u16)slot, (short)change, 0);
        }
        if (Ov002_IsCardActiveAt(player, slot, SILENT_MAGICIAN_LV4) && count < 5 &&
                count + change >= 5) {
            Ov002_QueueAddSlotEffect(player, slot, SILENT_MAGICIAN_LV8,
                    (u16)(((u8)((DUEL.turnPlayer == player) + 1) << 4) | 2), 0);
        }
        if (Ov002_IsCardActiveAt(player, slot, TOWER_OF_BABEL) && count < 4 && count + change >= 4) {
            Ov002CardWord *card = &SLOT(player, slot).card;
            u32 trigger = ((u32)player << 31) & 0x80000000;
            u16 id = card->id;
            u16 copy = COPY_AT(card);

            trigger |= TRIGGER_BITS(0);
            trigger |= ((u32)slot << 16) & 0x1f0000;
            trigger |= id;
            Ov002_TryTriggerEffect(trigger, copy, 0);
        }
    } else if (count > 0) {
        Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CHANGE_COUNTERS),
                (u16)slot, (short)change, 0);
    }
}
