#include "../game/ov002_effect_steps.h"

extern int Ov002_TrySummonSingleGraveTarget(void *self);

int Ov002_ResolveReviveGraveTarget(Ov002Effect *effect, int unusedPrevious) {
    Ov002_TrySummonSingleGraveTarget(effect);
    return 0;
}
