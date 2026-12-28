#include "../game/ov002_turn.h"

extern int Ov002_GetSlotCardId(int player, int slot);

/* Is this card in the slot, with its effect working, and not being taken off the field? */
int Ov002_IsCardActiveAt(int player, int slot, int cardId) {
    int result = 0;
    int active = 0;

    if (cardId == Ov002_GetSlotCardId(player, slot)) {
        u16 faceUp = SLOT(player, slot).faceUp;
        u32 flags = SLOT(player, slot).flags;

        if (EFFECT_ACTIVE(faceUp, flags)) {
            active = 1;
        }
    }
    if (active) {
        if (!(TURN.leavingSlots & (1 << (slot + player * 16)))) {
            result = 1;
        }
    }
    return result;
}
