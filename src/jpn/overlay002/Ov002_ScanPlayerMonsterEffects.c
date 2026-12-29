#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_events.h"
#include "../game/ov002_slot_stats.h"

int Ov002_ScanPlayerMonsterEffects(int player, int cardId) {
    while (gOv002_Duel.scanIndex < MONSTER_SLOTS) {
        unsigned slot = gOv002_Duel.scanIndex;
        if (Ov002_IsCardActiveAt(player, slot, cardId)) {
            Ov002CardWord *card = &gOv002_Duel.players[player & 1].slots[slot].card;
            unsigned short copy = COPY_AT(card);
            unsigned packed = CARD_TRIGGER(TRIGGER_BITS(EVENT_END_PHASE), player, slot, cardId);
            if (Ov002_TryTriggerEffect(packed, copy, 0)) {
                gOv002_Duel.scanIndex++;
                return 0;
            }
        }
        gOv002_Duel.scanIndex++;
    }
    return 1;
}
