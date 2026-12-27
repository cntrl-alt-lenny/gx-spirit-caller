#include "../game/ov002_effect_steps.h"

extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_DestroySlots(void *, int);

int Ov002_ResolveDestroyFittingSlots(Ov002Effect *effect, int unusedPrevious) {
    Ov002_DestroySlots(effect, Ov002_GetFittingSlots(effect));
    return 0;
}
