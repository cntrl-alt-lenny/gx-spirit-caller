#include "../game/ov002_effects.h"

extern int Card_IsMonster(int id);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

void Ov002_QueueMarkBothPlayersActiveCardsById(int cardId) {
    int player, slot, firstSlot, lastSlot;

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
                Ov002_QueueSetSlotFlag(player, slot, 5, 1);
            }
        }
    }
}
