#include "../game/ov002_field.h"

extern int Ov002_GetSlotCardId(int player, int slot);

/* The slot, from the back row or the field zone, or -1. */
int Ov002_FindFaceUpSpellOrTrap(int player, int cardId) {
    int slot;

    for (slot = FIRST_BACK_ROW; slot <= FIELD_SLOT; slot++) {
        int id = Ov002_GetSlotCardId(player, slot);

        if (id <= 0) {
            continue;
        }
        if (SLOT(player, slot).faceUp == 0) {
            continue;
        }
        if (id == cardId) {
            return slot;
        }
    }
    return -1;
}
