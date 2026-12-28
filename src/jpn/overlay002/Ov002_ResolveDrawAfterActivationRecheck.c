#include "../game/ov002_effect_steps.h"

/* The previous link is passed on, but Ov002_ResolveDrawCards ignores it. */
extern int Ov002_ResolveDrawCards(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveDrawAfterActivationRecheck(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002CardWord *entry = &DUEL.players[effect->player & 1].slots[effect->slot].card;
    if (effect->copy != entry->index * 2 + entry->player) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].slots[effect->slot].active == 0) {
        return 0;
    }
    if (Ov002_CanActivateEffect(effect, previous) == 0) {
        return 0;
    }
    return Ov002_ResolveDrawCards(effect, previous);
}
