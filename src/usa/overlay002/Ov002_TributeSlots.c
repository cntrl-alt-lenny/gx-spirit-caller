#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

/* Requests a tribute of the masked slots. Returns those of them that changed. */
int Ov002_TributeSlots(Ov002Effect *effect, int mask) {
    int changed = Ov002_MoveSlotsByEffect(effect, mask, GRAVE, 0x1000);
    return mask & changed;
}
