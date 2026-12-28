#include "../game/ov002_effect_steps.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov002_ResolveSummonNamedListChoice(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_ResolveMarkPlayerAndSummonFromList(Ov002Effect *effect, Ov002Effect *previous) {
    if (EFFECTS.resolveResult == RESOLVE_BEGIN) {
        Ov002_AddPlayerEffect(effect->player, effect->id, 1, 0);
    }
    return Ov002_ResolveSummonNamedListChoice(effect, previous);
}
