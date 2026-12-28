#include "../game/ov002_effect_steps.h"

extern int Ov002_TrySummonSingleGraveTarget(Ov002Effect *effect);

int Ov002_ResolveReviveGraveTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    Ov002_TrySummonSingleGraveTarget(effect);
    return 0;
}
