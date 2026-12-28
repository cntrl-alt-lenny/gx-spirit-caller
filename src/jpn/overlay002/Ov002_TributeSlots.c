#include "../game/ov002_chain.h"

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

/* Requests a tribute of the masked slots. Returns those of them that changed. */
int Ov002_TributeSlots(Ov002Effect *effect, int mask) {
    int changed = Ov002_MoveSlotsByEffect(effect, mask, GRAVE, 0x1000);
    return mask & changed;
}
