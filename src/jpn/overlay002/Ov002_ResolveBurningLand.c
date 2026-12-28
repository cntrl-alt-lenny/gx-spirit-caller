#include "../game/ov002_chain.h"

extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);

/* Requests destruction of both Field Spells, unless negated or the source is no longer the same
 * copy. */
int Ov002_ResolveBurningLand(Ov002Effect *effect) {
    if (effect->effectNegated) {
        return 0;
    }
    if (effect->copy !=
            DUEL.players[effect->player & 1].slots[effect->slot].card.index * 2 +
                    DUEL.players[effect->player & 1].slots[effect->slot].card.player) {
        return 0;
    }
    Ov002_DestroySlots(effect,
            (1 << FIELD_SLOT) | (1 << (FIELD_SLOT + 16)));
    return 0;
}
