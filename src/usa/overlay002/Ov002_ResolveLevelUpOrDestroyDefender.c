#include "../game/ov002_effect_steps.h"

extern int Ov002_ResolveSummonNamedListChoice(Ov002Effect *effect, Ov002Effect *previous);
/* This caller forwards its second argument. The callee reads only the first. */
extern int Ov002_ResolveDestroyBattleDefender(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveLevelUpOrDestroyDefender(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event == 5) {
        return Ov002_ResolveSummonNamedListChoice(effect, previous);
    }
    return Ov002_ResolveDestroyBattleDefender(effect, previous);
}
