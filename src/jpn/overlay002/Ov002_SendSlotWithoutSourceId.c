#include "../game/ov002_chain.h"

extern u32 Ov002_MoveSlotsByEffect(Ov002Effect *arg, u32 mask, int kind, int flags);

/* Like Ov002_SendSlotToGrave, but the effect's card id (a halfword) reads 0 during the call. */
int Ov002_SendSlotWithoutSourceId(Ov002Effect *effect, int player, int slot) {
    u32 mask = 1 << (slot + player * 16);
    u16 saved = effect->id;
    int r;

    effect->id = 0;
    r = (Ov002_MoveSlotsByEffect(effect, mask, GRAVE, 0) & mask) != 0;
    effect->id = saved;
    return r;
}
