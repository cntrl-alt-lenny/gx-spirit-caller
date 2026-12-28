#include "../game/ov002_effect_steps.h"

extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_ReturnSlotsToHand(Ov002Effect *effect, int mask);

int Ov002_ResolveReturnFittingSlotsToHand(Ov002Effect *effect) {
    Ov002_ReturnSlotsToHand(effect, Ov002_GetFittingSlots(effect));
    return 0;
}
