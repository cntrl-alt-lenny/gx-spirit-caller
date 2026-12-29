#include "../game/ov002_battle.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_events.h"
#include "../game/ov002_request.h"
#include "../game/ov002_slot_stats.h"

extern int Ov002_CheckPackedEffectActivation(unsigned int packed, unsigned short copy, int value);

/* A nonzero scan index keeps the slot while the player answers. */
int Ov002_OfferStandbyEffect(int player, int cardId) {
    if (DUEL.scanIndex == 0) {
        DUEL.scanIndex = FIRST_BACK_ROW;
        while (DUEL.scanIndex < FIELD_SLOT) {
            unsigned slot = DUEL.scanIndex;
            if (Ov002_IsCardActiveAt(player, slot, cardId)) {
                Ov002CardWord *word = &SLOT(player, slot).card;
                if (Ov002_CheckPackedEffectActivation(
                            CARD_TRIGGER(TRIGGER_BITS(EVENT_STANDBY), player, slot, cardId),
                            (u16)(COPY_AT(word)), 0)) {
                    Ov002_RequestCardPrompt(player, cardId);
                    return 0;
                }
            }
            DUEL.scanIndex++;
        }
    } else if (DUEL.replyValues[0]) {
        unsigned slot = DUEL.scanIndex;
        Ov002CardWord *word = &SLOT(player, slot).card;
        int slotId = Ov002_GetSlotCardId(player, slot);
        unsigned packed = (((u32)player << 31) & 0x80000000) | TRIGGER_BITS(EVENT_STANDBY) |
                          ((slot << 16) & 0x1f0000);
        packed |= (u16)slotId;
        Ov002_QueueEffectWithoutValue(packed, (u16)(COPY_AT(word)));
        DUEL.scanIndex = 0;
        return 0;
    }
    return 1;
}
