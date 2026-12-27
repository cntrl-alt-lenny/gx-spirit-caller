#include "../game/ov002_effect_steps.h"

extern int Ov002_TryDestroyFirstTarget(void *self);

/* The helper rechecks the first target and its slot test before attempting destruction. */
int Ov002_ResolveDestroyTarget(Ov002Effect *effect, int unusedPrevious) {
    Ov002_TryDestroyFirstTarget(effect);
    return 0;
}
