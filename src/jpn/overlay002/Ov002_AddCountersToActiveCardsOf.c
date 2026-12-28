#include "../game/ov002_effects.h"

extern int Card_IsMonster(int id);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern void Ov002_QueueSetSlotCounterByAddition(int player, int slot, unsigned int amount);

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
