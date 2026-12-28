#include "../game/ov002_field.h"

extern int Ov002_SlotMatchesCardId(int a, int b, int c);

int Ov002_CountFaceUpSlotMatches(int player, int cardId) {
    int slot;
    int count = 0;

    for (slot = 0; slot <= FIELD_SLOT; slot++) {
        if (Ov002_SlotMatchesCardId(player, slot, cardId)) {
            if (SLOT(player, slot).faceUp) {
                count++;
            }
        }
    }
    return count;
}
