#include "../game/ov002_chain.h"

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

/* Requests destruction of the masked slots. Returns the mask of changed slots. */
int Ov002_DestroySlots(Ov002Effect *effect, int mask) {
    return Ov002_MoveSlotsByEffect(effect, mask, GRAVE, 2);
}
