#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

/* Requests destruction of the masked slots. Returns the mask of changed slots. */
int Ov002_DestroySlots(Ov002Effect *effect, int mask) {
    return Ov002_MoveSlotsByEffect(effect, mask, GRAVE, 2);
}
