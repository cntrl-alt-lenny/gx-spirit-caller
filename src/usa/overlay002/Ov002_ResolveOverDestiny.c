#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_ResolveSummonFilteredDeckChoice(Ov002Effect *effect, Ov002Effect *unusedPrevious);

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
