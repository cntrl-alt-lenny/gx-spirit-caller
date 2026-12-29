#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve_moves.h"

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
