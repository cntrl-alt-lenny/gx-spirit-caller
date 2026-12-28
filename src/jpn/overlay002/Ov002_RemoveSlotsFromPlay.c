#include "../game/ov002_chain.h"

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

/* Requests removal of the masked slots from play. Returns the mask of changed slots. */
int Ov002_RemoveSlotsFromPlay(Ov002Effect *effect, int mask, int flags) {
    return Ov002_MoveSlotsByEffect(effect, mask, REMOVED, flags);
}
