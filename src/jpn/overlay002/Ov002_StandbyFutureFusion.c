#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CanIncreaseSlotCounter(int arg0, int arg1);
extern void Ov002_QueueIncrementOrResetSlotCounter(int player, int slot, int increment);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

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
                        Ov002_TryTriggerEffect((((unsigned)player << 31) & 0x80000000) |
                                                       TRIGGER_BITS(EVENT_STANDBY) |
                                                       (((unsigned)slot << 16) & 0x1f0000) |
                                                       FUTURE_FUSION,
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
