#include "game/ov002_effect_steps.h"
#include "game/ov002_resolve_moves.h"
#include "game/ov002_resolve_summon.h"

int Ov002_ResolveLevelUpOrDestroyDefender(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event == EVENT_END_PHASE) {
        return Ov002_ResolveSummonNamedListChoice(effect, previous);
    }
    return Ov002_ResolveDestroyBattleDefender(effect, previous);
}
