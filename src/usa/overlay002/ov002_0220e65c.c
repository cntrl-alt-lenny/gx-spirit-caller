#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_resolve_moves.h"

/* The helper rechecks the first target and its slot test before attempting destruction. */
int Ov002_ResolveDestroyTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    Ov002_TryDestroyFirstTarget(effect);
    return 0;
}
