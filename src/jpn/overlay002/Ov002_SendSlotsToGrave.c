#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

/* Requests a move of the masked slots to the Graveyard. Returns the mask of changed slots. */
int Ov002_SendSlotsToGrave(Ov002Effect *effect, int mask) {
    return Ov002_MoveSlotsByEffect(effect, mask, GRAVE, 0);
}
