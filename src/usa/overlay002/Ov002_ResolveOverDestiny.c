#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_resolve_summon.h"

/* On the first step the target must still be in the Graveyard. */
int Ov002_ResolveOverDestiny(Ov002Effect *effect, Ov002Effect *previous) {
    if (EFFECTS.resolveResult == RESOLVE_BEGIN) {
        int copy = Ov002_GetTargetCopy(effect, 0);
        if (Ov002_FindInGrave(effect->player, copy) < 0) {
            return 0;
        }
    }
    return Ov002_ResolveSummonFilteredDeckChoice(effect, previous);
}
