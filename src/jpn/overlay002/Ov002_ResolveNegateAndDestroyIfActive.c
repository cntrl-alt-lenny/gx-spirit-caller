#include "../game/ov002_effect_steps.h"

extern int Ov002_ResolveNegateAndDestroyEffect(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_ResolveNegateAndDestroyIfActive(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002CardWord *w = &SLOT(effect->player, effect->slot).card;

    if (effect->copy != COPY_AT(w)) {
        return 0;
    }
    if (SLOT(effect->player, effect->slot).faceUp == 0) {
        return 0;
    }
    return Ov002_ResolveNegateAndDestroyEffect(effect, previous);
}
