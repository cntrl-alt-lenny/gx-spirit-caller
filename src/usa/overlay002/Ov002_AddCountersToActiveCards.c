#include "../game/ov002_effects.h"
#include "../game/card_text.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_stats.h"

void Ov002_AddCountersToActiveCards(int cardId, int amount) {
    int player;
    int slot;
    int firstSlot;
    int lastSlot;

    if (Card_IsMonster(cardId) != 0) {
        firstSlot = 0;
        lastSlot = LAST_MONSTER_SLOT;
    } else {
        firstSlot = FIRST_BACK_ROW;
        lastSlot = FIELD_SLOT - 1;
    }
    for (player = 0; player < 2; player++) {
        for (slot = firstSlot; slot <= lastSlot; slot++) {
            if (Ov002_IsCardActiveAt(player, slot, cardId) != 0) {
                Ov002_QueueSetSlotCounterByAddition(player, slot, amount);
            }
        }
    }
}
