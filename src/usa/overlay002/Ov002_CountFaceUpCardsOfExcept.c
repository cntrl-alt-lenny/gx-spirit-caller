#include "../game/ov002_effects.h"

extern int Card_IsMonster(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_SlotMatchesCardId(int a, int b, int c);

/* Count the player's face-up copies of a card outside exceptSlot whose flags have bits 1 and 2
 * clear. A monster counts by name in the monster zones, another card by id in the other zones. */
int Ov002_CountFaceUpCardsOfExcept(int player, int cardId, int exceptSlot) {
    int i;
    int count = 0;
    if (Card_IsMonster(cardId)) {
        char *row = ROW_BYTES(player);
        for (i = 0; i < MONSTER_SLOTS; i++, row += sizeof(Ov002Slot)) {
            if (Ov002_GetSlotCardId(player, i) > 0 && i != exceptSlot &&
                    Ov002_SlotMatchesCardId(player, i, cardId) && CURSOR_SLOT(row).faceUp) {
                u32 flags = CURSOR_SLOT(row).flags;
                if ((((flags >> 1) | (flags >> 2)) & 1) == 0) {
                    count++;
                }
            }
        }
    } else {
        char *row = ROW_BYTES(player) + FIRST_BACK_ROW * sizeof(Ov002Slot);
        for (i = FIRST_BACK_ROW; i <= FIELD_SLOT; i++, row += sizeof(Ov002Slot)) {
            int id = Ov002_GetSlotCardId(player, i);
            if (id > 0 && i != exceptSlot && id == cardId && CURSOR_SLOT(row).faceUp) {
                u32 flags = CURSOR_SLOT(row).flags;
                if ((((flags >> 1) | (flags >> 2)) & 1) == 0) {
                    count++;
                }
            }
        }
    }
    return count;
}
