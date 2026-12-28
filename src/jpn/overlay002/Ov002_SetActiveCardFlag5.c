#include "../game/ov002_effects.h"

extern int Card_IsMonster(int id);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);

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
