#include "../game/ov002_effect_steps.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_resolve_summon.h"

int Ov002_ResolveCallOfTheMummy(Ov002Effect *effect, Ov002Effect *previous) {
    if (EFFECTS.resolveResult == RESOLVE_BEGIN) {
        if (Ov002_CountMonsters(effect->player) != 0) {
            return 0;
        }
    }
    return Ov002_ResolveSpecialSummonFromHand(effect, previous);
}
