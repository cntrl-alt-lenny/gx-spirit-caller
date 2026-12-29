#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve_summon.h"

int Ov002_ResolveMarkPlayerAndSummonFromList(Ov002Effect *effect, Ov002Effect *previous) {
    if (EFFECTS.resolveResult == RESOLVE_BEGIN) {
        Ov002_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
    }
    return Ov002_ResolveSummonNamedListChoice(effect, previous);
}
