#include "../game/ov002_effects.h"
#include "../game/card_text.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_slot_stats.h"

/* Counts the player's active cards with this ID whose counter has the given value. Monsters are
 * looked for in the monster zones, other cards in the back row and the field slot. */
int Ov002_CountEnabledCardsWithCounter(int player, int cardId, int counter) {
    int firstSlot;
    int lastSlot;
    int slot;
    int count;
    char *cursor;

    count = 0;
    if (Card_IsMonster(cardId) != 0) {
        firstSlot = 0;
        lastSlot = LAST_MONSTER_SLOT;
    } else {
        firstSlot = FIRST_BACK_ROW;
        lastSlot = FIELD_SLOT;
    }
    if (firstSlot <= lastSlot) {
        cursor = (char *)&DUEL + PLAYER_OFFSET(player) + SLOT_OFFSET(firstSlot);
        slot = firstSlot;
        do {
            int id = Ov002_GetSlotCardId(player, slot);

            if (id == cardId) {
                u32 flags = CURSOR_SLOT(cursor).flags;
                u16 faceUp = CURSOR_SLOT(cursor).faceUp;

                if (EFFECT_ACTIVE(faceUp, flags) != 0) {
                    if (counter == CURSOR_SLOT(cursor).counter) {
                        count++;
                    }
                }
            }
            slot++;
            cursor += sizeof(Ov002Slot);
        } while (slot <= lastSlot);
    }
    return count;
}
