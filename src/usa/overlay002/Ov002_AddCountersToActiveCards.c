#include "../game/ov002_effects.h"

extern int Card_IsMonster(int id);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern void Ov002_QueueSetSlotCounterByAddition(int player, int slot, unsigned int amount);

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
