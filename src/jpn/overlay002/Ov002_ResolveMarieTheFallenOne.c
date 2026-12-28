#include "../game/ov002_effect_steps.h"

extern int Ov002_FindInGrave(int player, int copy);
extern int Ov002_ResolveLifePointChanges(Ov002Effect *effect, Ov002Effect *unusedPrevious);

/* Only while this copy is still in the Graveyard. */
int Ov002_ResolveMarieTheFallenOne(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_FindInGrave(effect->player, effect->copy) < 0) {
        return 0;
    }
    return Ov002_ResolveLifePointChanges(effect, previous);
}
