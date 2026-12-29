#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_events.h"
#include "../game/ov002_slot_stats.h"

int Ov002_ScanBothBackRowEffects(int cardId) {
    while (gOv002_Duel.scanIndex < 2 * MONSTER_SLOTS) {
        int side;
        unsigned slot = gOv002_Duel.scanIndex % MONSTER_SLOTS + FIRST_BACK_ROW;
        side = gOv002_Duel.turnPlayer ^ (gOv002_Duel.scanIndex / MONSTER_SLOTS);
        if (Ov002_IsCardActiveAt(side, slot, cardId)) {
            Ov002CardWord *card = &gOv002_Duel.players[side & 1].slots[slot].card;
            unsigned packed = CARD_TRIGGER(TRIGGER_BITS(EVENT_END_PHASE), side, slot, cardId);
            if (Ov002_TryTriggerEffect(packed, (u16)COPY_AT(card), 0)) {
                gOv002_Duel.scanIndex++;
                return 0;
            }
        }
        gOv002_Duel.scanIndex++;
    }
    return 1;
}
