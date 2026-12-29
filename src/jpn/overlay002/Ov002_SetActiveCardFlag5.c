#include "../game/ov002_effects.h"
#include "../game/card_text.h"
#include "../game/ov002_slot_stats.h"

/* Sets flag 5 on every active copy of the card that the player has in the row for its kind. */
void Ov002_SetActiveCardFlag5(int player, int cardId) {
    int slot;
    int last;
    char *cursor;

    if (Card_IsMonster(cardId) != 0) {
        slot = 0;
        last = LAST_MONSTER_SLOT;
    } else {
        slot = FIRST_BACK_ROW;
        last = FIELD_SLOT - 1;
    }
    if (slot > last) {
        return;
    }
    cursor = (char *)&DUEL + PLAYER_OFFSET(player) + SLOT_OFFSET(slot);
    do {
        if (Ov002_IsCardActiveAt(player, slot, cardId) != 0) {
            CURSOR_SLOT(cursor).flags |= 0x20;
        }
        slot++;
        cursor += sizeof(Ov002Slot);
    } while (slot <= last);
}
