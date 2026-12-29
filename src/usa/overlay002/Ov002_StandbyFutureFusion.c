#include "../game/ov002_tables.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_stats.h"

int Ov002_StandbyFutureFusion(int player) {
    if (DUEL.scanIndex <= FIELD_SLOT - FIRST_BACK_ROW) {
        int side = player & 1;
        int slot;
        do {
            slot = DUEL.scanIndex + FIRST_BACK_ROW;
            if (Ov002_GetSlotCardId(player, slot) == FUTURE_FUSION) {
                if (DUEL.players[side].slots[slot].faceUp &&
                        Ov002_CanIncreaseSlotCounter(player, slot)) {
                    unsigned flags;
                    unsigned faceUp;
                    Ov002_QueueIncrementOrResetSlotCounter(player, slot, 1);
                    flags = DUEL.players[side].slots[slot].flags;
                    faceUp = DUEL.players[side].slots[slot].faceUp;
                    if (EFFECT_ACTIVE(faceUp, flags)) {
                        Ov002_TryTriggerEffect(
                                CARD_TRIGGER(TRIGGER_BITS(EVENT_STANDBY), player, slot,
                                        FUTURE_FUSION),
                                (u16)(COPY(DUEL.players[side].slots[slot].card)), 0);
                    }
                    DUEL.scanIndex++;
                    return 0;
                }
            }
            DUEL.scanIndex++;
        } while (DUEL.scanIndex <= FIELD_SLOT - FIRST_BACK_ROW);
    }
    return 1;
}
