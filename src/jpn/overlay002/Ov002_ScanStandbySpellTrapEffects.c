#include "../game/ov002_battle.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_events.h"
#include "../game/ov002_slot_stats.h"

/* The scan starts at the first back row slot and includes the field slot. */
int Ov002_ScanStandbySpellTrapEffects(int player, int cardId) {
    while (DUEL.scanIndex <= FIELD_SLOT - FIRST_BACK_ROW) {
        u32 slot = DUEL.scanIndex + FIRST_BACK_ROW;
        if (Ov002_IsCardActiveAt(player, slot, cardId)) {
            Ov002Slot *entry = &SLOT(player, slot);
            if (Ov002_TryTriggerEffect(
                        CARD_TRIGGER(TRIGGER_BITS(EVENT_STANDBY), player, slot, cardId),
                        (u16)(COPY(entry->card)), 0)) {
                DUEL.scanIndex++;
                return 0;
            }
        }
        ++DUEL.scanIndex;
    }
    return 1;
}
