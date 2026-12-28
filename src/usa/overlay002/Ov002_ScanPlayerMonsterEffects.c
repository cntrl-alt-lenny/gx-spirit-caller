#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);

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
