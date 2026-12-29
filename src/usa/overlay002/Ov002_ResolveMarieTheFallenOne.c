#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_resolve.h"

/* Only while this copy is still in the Graveyard. */
int Ov002_ResolveMarieTheFallenOne(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_FindInGrave(effect->player, effect->copy) < 0) {
        return 0;
    }
    return Ov002_ResolveLifePointChanges(effect, previous);
}
