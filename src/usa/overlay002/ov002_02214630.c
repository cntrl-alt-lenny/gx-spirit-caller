#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve_summon.h"
#include "../game/ov002_summon.h"

int Ov002_ResolveReviveGraveTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    Ov002_TrySummonSingleGraveTarget(effect);
    return 0;
}
