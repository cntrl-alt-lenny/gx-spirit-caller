#include "../game/ov002_effect_steps.h"

extern int Ov002_ResolveLifePointChanges(Ov002Effect *effect, Ov002Effect *unusedPrevious);

/* The card must still be face up in its slot and meet its conditions. */
int Ov002_ResolveRecheckLifePointEffect(Ov002Effect *effect, Ov002Effect *previous) {
    int slot = effect->slot;

    if (effect->copy != COPY(SLOT(effect->player, slot).card)) {
        return 0;
    }
    if (SLOT(effect->player, slot).faceUp == 0) {
        return 0;
    }
    if (Ov002_CanActivateEffect(effect, (void *)previous) == 0) {
        return 0;
    }
    return Ov002_ResolveLifePointChanges(effect, previous);
}
