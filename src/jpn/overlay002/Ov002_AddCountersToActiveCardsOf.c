#include "../game/ov002_effects.h"
#include "../game/card_text.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_stats.h"

void Ov002_AddCountersToActiveCardsOf(int player, int cardId, int amount) {
    int slot, lastSlot;

    if (Card_IsMonster(cardId) != 0) {
        slot = 0;
        lastSlot = LAST_MONSTER_SLOT;
    } else {
        slot = FIRST_BACK_ROW;
        lastSlot = FIELD_SLOT - 1;
    }
    for (; slot <= lastSlot; slot++) {
        if (Ov002_IsCardActiveAt(player, slot, cardId) != 0) {
            Ov002_QueueSetSlotCounterByAddition(player, slot, amount);
        }
    }
}
