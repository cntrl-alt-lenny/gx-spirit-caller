#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"

/* Requests removal of the masked slots from play. Returns the mask of changed slots. */
int Ov002_RemoveSlotsFromPlay(Ov002Effect *effect, int mask, int flags) {
    return Ov002_MoveSlotsByEffect(effect, mask, REMOVED, flags);
}
