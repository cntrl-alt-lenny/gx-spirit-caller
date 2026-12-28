#include "../game/ov002_effect_steps.h"

extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);

int Ov002_ResolveDestroyFittingSlots(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    Ov002_DestroySlots(effect, Ov002_GetFittingSlots(effect));
    return 0;
}
