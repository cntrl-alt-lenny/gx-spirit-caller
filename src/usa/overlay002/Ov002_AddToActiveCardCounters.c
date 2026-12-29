#include "../game/ov002_effects.h"
#include "../game/card_text.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_slot_stats.h"

/* Add to the counter of every active copy of a card on one side. The field slot is not searched. */
void Ov002_AddToActiveCardCounters(int player, int cardId, int amount) {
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
            SLOT(player, slot).counter += amount;
        }
    }
}
