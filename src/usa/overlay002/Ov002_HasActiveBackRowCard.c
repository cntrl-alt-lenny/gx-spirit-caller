#include "../game/ov002_effects.h"

extern int Ov002_GetSlotCardId(int player, int slot);

int Ov002_HasActiveBackRowCard(int player, int cardId) {
    int slot;
    char *cursor = ROW_BYTES(player) + SLOT_OFFSET(FIRST_BACK_ROW);

    for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++, cursor += sizeof(Ov002Slot)) {
        if (cardId == Ov002_GetSlotCardId(player, slot)) {
            if (EFFECT_ACTIVE(CURSOR_SLOT(cursor).active, CURSOR_SLOT(cursor).flags)) {
                return 1;
            }
        }
    }
    return 0;
}
