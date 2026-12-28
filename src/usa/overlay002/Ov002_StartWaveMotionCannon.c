#include "../game/ov002_chain.h"

extern int Ov002_GetSlotCounterBelowLimit(int player, int slot);
extern int Ov002_SendSlotWithoutSourceId(Ov002Effect *effect, int player, int slot);

/* targets[1] keeps the counter of the slot, read before the card leaves. */
int Ov002_StartWaveMotionCannon(Ov002Effect *effect) {
    effect->targets[1] = Ov002_GetSlotCounterBelowLimit(effect->player, effect->slot);
    Ov002_SendSlotWithoutSourceId(effect, effect->player, effect->slot);
    return 1;
}
