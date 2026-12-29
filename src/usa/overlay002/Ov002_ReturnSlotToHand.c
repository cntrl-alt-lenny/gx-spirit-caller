#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

/* Requests a move of one slot's card to the hand. Returns 1 if the slot changed. */
int Ov002_ReturnSlotToHand(Ov002Effect *effect, int player, int slot) {
    int bit = slot + (player << 4);
    u32 mask = 1u << bit;
    return (Ov002_MoveSlotsByEffect(effect, mask, HAND, 0) & mask) ? 1 : 0;
}
