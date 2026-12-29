#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

/* Requests a move of the masked slots to the hand. Returns the mask of changed slots. */
int Ov002_ReturnSlotsToHand(Ov002Effect *effect, int mask) {
    return Ov002_MoveSlotsByEffect(effect, mask, HAND, 0);
}
